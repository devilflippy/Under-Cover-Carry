// UnderCoverCarry : la page « Personnaliser » dans la vraie roue du jeu. Les 8 cartes de la roue sont les donnees d'un objet du jeu,
// « WeaponWheelRoot » (releve du 26/12) : ici, on le trouve, on change des nombres dans ses cartes, on previent l'ecran, on rend tout.
// Jamais de reference ecrite, seulement des nombres : le ramasse-miettes du jeu n'est pas concerne.
#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>

namespace page {
constexpr uint32_t kRoot = 0xAAE9639C, kRootClass = 0x9010666B, kCardClass = 0x03E58BAA;
constexpr uint64_t kNotify = 0x329EE9EE5730DA8C; // nom de l'objet, adresse du champ
// places dans la racine
constexpr int kCards = 0x20, kCategory = 0x6C, kName = 0x70, kFocus = 0xFC, kTabWeapon = 0x108, kModify = 0x18C;
constexpr int kBackPrompt = 0x138, kModifyPrompt = 0x139;
constexpr int kTabs[] = {0x183, 0x184}; // coupes par le jeu pendant Personnaliser : passer a l'onglet OBJETS
// places dans une carte (releve : essais/page-20261226-014424.log)
constexpr int kIndex = 0x0C, kPicture = 0x10, kVisible = 0x18, kEnabled = 0x19, kOwned = 0x1A, kTeal = 0x1E, kEmpty = 0x1F, kBand = 0x20,
              kNow = 0x70, kTotal = 0x74, kMultiple = 0x78, kSize = 0x90;
struct Card { uint8_t b[kSize]; };

inline uint64_t g_base = 0;
inline bool copy(uint64_t from, void* to, size_t n) {
    SIZE_T got = 0;
    return from >= 0x10000 && from < 0x7FFFFFFF0000 && ReadProcessMemory(GetCurrentProcess(), (void*)from, to, n, &got) && got == n;
}
template <class T> T peek(uint64_t from) { T v{}; return copy(from, &v, sizeof v) ? v : T{}; }
inline uint32_t class_of(uint64_t object) { return peek<uint32_t>(peek<uint64_t>(object) + 0x18); }

inline bool start(uint64_t base) {
    constexpr uint8_t resolve[] = {0x56, 0x48, 0x83, 0xEC, 0x30, 0x85, 0xC9, 0x0F, 0x84, 0x8D, 0x00, 0x00, 0x00, 0x89, 0xCE};
    constexpr uint8_t take[] = {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x28};
    constexpr uint8_t give[] = {0x48, 0x8B, 0x01, 0xFF, 0x49, 0x10, 0x75, 0x2A, 0x49, 0xB8, 0x00, 0x00};
    uint8_t now[15];
    const bool ok = copy(base + 0x1540FD0, now, 15) && !memcmp(now, resolve, 15) && copy(base + 0x4B40, now, 12) && !memcmp(now, take, 12) &&
                    copy(base + 0x4D9DAB0, now, 12) && !memcmp(now, give, 12);
    g_base = ok ? base : 0;
    return ok;
}
inline uint64_t binding(uint32_t name = kRoot) { // la table des objets de l'interface, par nom ; meme lecture que VISE (MIT)
    const uint32_t groups = peek<uint32_t>(g_base + 0x9E24948);
    const uint64_t store = peek<uint64_t>(g_base + 0x9E24950);
    if (!store || !groups || groups > 4096 || (groups & (groups - 1))) return 0;
    uint32_t h = name;
    h = (h ^ (h >> 16)) * 0x85EBCA6Bu; h = (h ^ (h >> 13)) * 0xC2B2AE35u; h ^= h >> 16;
    for (uint32_t probe = 0; probe < groups; ++probe) {
        const uint64_t group = store + (uint64_t)(((h >> 7) + probe) & (groups - 1)) * 0x190;
        uint8_t mark[16];
        if (!copy(group, mark, 16)) return 0;
        bool hole = false;
        for (int s = 0; s < 16; ++s) {
            hole |= mark[s] == 0x80;
            const uint64_t entry = group + 0x10 + s * 0x18;
            if (mark[s] == (h & 0x7F) && peek<uint32_t>(entry) == name) return peek<uint64_t>(entry + 8);
        }
        if (hole) return 0;
    }
    return 0;
}
inline uint64_t resolve(uint32_t handle) {
    uint64_t object = 0;
    void* mutex = (void*)(g_base + 0x0AAD44E0);
    __try {
        ((void (*)(void*))(g_base + 0x4B40))(mutex);
        __try { object = (uint64_t)((void* (*)(uint32_t))(g_base + 0x1540FD0))(handle); }
        __finally { ((void (*)(void*))(g_base + 0x4D9DAB0))(mutex); }
    } __except (EXCEPTION_EXECUTE_HANDLER) { object = 0; }
    return object;
}
// la racine et ses 8 cartes ; a refaire a chaque image, le jeu deplace ses objets
struct View {
    uint64_t root = 0, card[8] = {};
    bool find() {
        root = 0;
        const uint64_t b = binding();
        const uint32_t handle = b && peek<uint32_t>(b + 0x4C8) == kRootClass ? peek<uint32_t>(b + 0x4C0) : 0;
        const uint64_t r = (handle & 0x8000000Fu) == 0x80000002u ? resolve(handle) : 0;
        if (!r || class_of(r) != kRootClass) return false;
        const uint64_t items = peek<uint64_t>(peek<uint64_t>(r + kCards) + 8);
        if (peek<uint32_t>(items + 8) != 8 || peek<uint32_t>(items + 16) != 8) return false;
        for (int i = 0; i < 8; ++i) {
            card[i] = peek<uint64_t>(peek<uint64_t>(items + 0x28 + 8 * i) + 8);
            if (class_of(card[i]) != kCardClass || peek<int>(card[i] + kIndex) != i) return false;
        }
        root = r;
        return true;
    }
    bool modify() const { return peek<uint8_t>(root + kModify) && peek<uint8_t>(root + kTabWeapon); }
};
// l'ecran de la roue affiche par le jeu : 4 la roue normale, 5 l'inventaire du coffre (WeaponWheelController._currentSubscreenScreenId)
constexpr uint32_t kControl = 0xD00D4C5F, kControlClass = 0xE39F9FE0;
constexpr int kScreenAt = 0x1C, kTrunkScreen = 5;
inline uint64_t control() {
    const uint64_t b = binding(kControl);
    const uint32_t handle = b && peek<uint32_t>(b + 0x4C8) == kControlClass ? peek<uint32_t>(b + 0x4C0) : 0;
    const uint64_t c = (handle & 0x8000000Fu) == 0x80000002u ? resolve(handle) : 0;
    return c && class_of(c) == kControlClass ? c : 0;
}
inline int screen_id() { const uint64_t c = control(); return c ? peek<int>(c + kScreenAt) : 0; }
constexpr bool workshop(int screen, bool enabled) { return enabled && screen == kTrunkScreen; }
inline bool write(uint64_t at, const void* what, size_t n) {
    __try { memcpy((void*)at, what, n); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
// n'ecrit et ne previent que si la valeur change
using Tell = void (*)(uint64_t address);
inline int put(uint64_t at, const void* what, size_t n, Tell tell) {
    uint8_t now[8];
    if (n > 8 || !copy(at, now, n) || !memcmp(now, what, n)) return 0;
    if (!write(at, what, n)) return 0;
    tell(at);
    return 1;
}
struct Field { int at, size; };
constexpr Field kWritten[] = {{kPicture, 8}, {kVisible, 1}, {kEnabled, 1}, {kOwned, 1}, {0x1C, 1}, {0x1D, 1}, {kTeal, 1}, {kEmpty, 1}, {kBand, 4},
                              {0x4C, 4}, {0x50, 4}, {0x60, 1}, {0x61, 1}, {0x62, 1}, {0x63, 1}, {0x64, 1}, {0x65, 1}, {0x66, 1}, {0x67, 1},
                              {0x68, 1}, {0x69, 1}, {0x6A, 1}, {0x6B, 1}, {kNow, 4}, {kTotal, 4}, {kMultiple, 1}};
// Un champ de la racine se previent par son adresse ; une carte est un autre objet, a prevenir en entier (essai 2 : sinon elle n'est pas redessinee)
constexpr uint64_t kObject = 0x73E57080F44AEB90;
inline int put(uint64_t card, const Card& want, Tell redraw) {
    int n = 0;
    for (const Field& f : kWritten) n += put(card + f.at, want.b + f.at, f.size, [](uint64_t) {});
    if (n) redraw(card);
    return n;
}

// Les images : la table du jeu, objet -> images (entrees de 48 octets : cle, puis deux listes de 24 octets par ligne)
struct Sheet { uint64_t rows = 0; uint32_t count = 0; };
inline Sheet sheet(uint32_t item) {
    const uint64_t table = peek<uint64_t>(g_base + 0xABB75A0), list = peek<uint64_t>(table + 0x110);
    uint32_t low = 0, high = peek<uint16_t>(table + 0x118);
    const uint32_t end = high;
    while (low < high) { const uint32_t mid = (low + high) / 2; if (peek<uint32_t>(list + mid * 0x30ull) < item) low = mid + 1; else high = mid; }
    const uint64_t e = list + low * 0x30ull;
    if (low >= end || peek<uint32_t>(e) != item) return {};
    return {peek<uint64_t>(e + 8 + 0x18), peek<uint16_t>(e + 8 + 0x20)};
}
// l'arme dont la carte montre cette image
inline bool shows(uint32_t weapon, uint64_t picture) {
    const Sheet s = sheet(weapon);
    for (uint32_t i = 0; picture && i < s.count && i < 64; ++i) if (peek<uint64_t>(s.rows + 24ull * i) == picture) return true;
    return false;
}
// Les pieces n'ont pas d'image a elles dans cette table : les icones du jeu, celles de la ligne « Modif. » (nom -> cle : name64.py)
constexpr uint64_t kSight = 0x71D91237CCC42535, kMuzzle = 0x454CBC52CE49161D, kMagazine = 0x6047D9A37249BF8E, kGrip = 0x020E9FDB6FCCFFC0,
                   kAccessory = 0xFBDC707049D4F07C; // mod_weapon_sight, _muzzle, _magazine, _grip, _accessory

} // namespace page
