// Leonida: fits a part on the gun in hand, or takes it off. Any slot: sight, grip, muzzle, magazine.
// Nothing runs by itself and nothing waits: a Job is started, then its step() is called once a frame until it is over.
// No job, no cost. No menu, no file: the caller gives a way to call natives, and a log.
//
// The inventory can hold several copies of one gun (one in hand, others put away). Fitting "the M4" may therefore dress
// the wrong one, which is what a trial of 25/12/2026 did. Here the copy is read from the hand itself.
//
//   montage::start(call, log, image);   // once, on the script thread; validate the game before use
//   montage::Job job; job.start(slot, part);             // part 0: empty the slot
//   job.step(ped, GetTickCount64());                          // each frame; job.state, then job.why
//   job.start(slot, part, &guid);                            // another copy than the one in hand, a stored gun
//   montage::state_of(ped, slot, part);                       // 1 on the gun in hand, 0 not, -1 cannot be read
//
// The search of the places, the transactions, the fitted mark and the addresses of game 1.0.2.1 come from Kerosene,
// MIT license: src/wallet.cpp, src/weaponmods.cpp, src/inventory.cpp.
// Needs __try: MSVC, or clang with -fms-extensions.
#pragma once
#include <windows.h>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#ifdef _MSC_VER
#define MONTAGE_APART __declspec(noinline)
#else
#define MONTAGE_APART __attribute__((noinline))
#endif

namespace montage {
// Calls a native with n arguments of 64 bits; the first two words of its answer go to out. False: not called.
using Call = bool (*)(uint64_t native, const uint64_t* args, int n, uint64_t out[2]);
using Log = void (*)(const char* text);
inline Call g_call = nullptr;
inline Log g_log = nullptr;
inline void say(const char* text, ...) {
    if (!g_log) return;
    char line[400];
    va_list a; va_start(a, text); vsnprintf(line, sizeof line, text, a); va_end(a);
    g_log(line);
}
struct Ped { uint64_t a = 0, b = 0; };
struct Args {
    uint64_t v[12]; int n = 0;
    void put(int x) { v[n++] = (uint32_t)x; }
    void put(uint32_t x) { v[n++] = x; }
    void put(bool x) { v[n++] = x; }
    void put(void* x) { v[n++] = (uint64_t)x; }
    void put(Ped x) { v[n++] = x.a; v[n++] = x.b; }
};
template <class... A> uint64_t invoke_native(uint64_t native, A... a) {
    Args in; (in.put(a), ...);
    uint64_t out[2] = {};
    return g_call && g_call(native, in.v, in.n, out) ? out[0] : 0;
}
template <class... A> bool native_true(uint64_t native, A... a) { return (invoke_native(native, a...) & 0xFF) != 0; }
constexpr uint64_t kInventory = 0x5C09919CEC2DCB5D, kItem = 0x3B546F7668FF1710, kChild = 0xD4C7C4BB3265B7A0,
    kEquip = 0x7AD89F2F8CBCEE1D, kHeld = 0xA8FED2547BDA3A0F, kTake = 0xAB6883F352096D4D, kGameBase = 0x5649534547424153;
constexpr uint32_t kBareHands = 0x5595784F;

// ---- the inventory
struct Guid { uint64_t a = 0, b = 0; bool operator==(const Guid& o) const { return a == o.a && b == o.b; } };
struct Record {
    alignas(16) uint8_t b[0x200] = {};
    uint32_t u(int at) const { uint32_t v; memcpy(&v, b + at, 4); return v; }
    Guid guid() const { Guid g; memcpy(&g, b, 16); return g; }
    Guid parent() const { Guid g; memcpy(&g, b + 0x14, 16); return g; }
    uint32_t item() const { return u(0x10); }
    uint32_t slot() const { return u(0x24); }
    bool fitted() const { return b[0x28] != 0; }
    uint32_t kids() const { return u(0x38); }
};
inline bool read(int inv, Guid g, Record& r) {
    alignas(16) uint64_t at[4] = {g.a, g.b, 0, 0};
    r = Record{};
    return native_true(kItem, inv, (void*)at, (void*)r.b, false);
}
inline bool child(int inv, Guid g, uint32_t i, Record& r) {
    alignas(16) uint64_t at[4] = {g.a, g.b, 0, 0};
    r = Record{};
    return native_true(kChild, inv, (void*)at, i, (void*)r.b);
}
inline int inventory(Ped p) { return (int)invoke_native(kInventory, p); }

// the parts on the gun, three levels down; those hanging from a part that is put away are not on the gun
// away: those too, for what was bought with another handguard
inline std::vector<Record> parts(int inv, Guid gun, bool away = false) {
    std::vector<Record> all;
    struct Node { Guid g; int depth; };
    std::vector<Node> todo{{gun, 0}};
    while (!todo.empty() && all.size() < 256) {
        const Node n = todo.back(); todo.pop_back();
        Record r;
        if (!read(inv, n.g, r)) continue;
        const uint32_t kids = r.kids();
        for (uint32_t i = 0; i < kids && i < 128; ++i) {
            Record c;
            if (!child(inv, n.g, i, c)) continue;
            all.push_back(c);
            if (n.depth < 2 && c.kids() && (away || c.fitted())) todo.push_back({c.guid(), n.depth + 1});
        }
    }
    return all;
}
// bought for this very copy: the game keeps a part under its gun, fitted or put away
inline bool bought(int inv, Guid gun, uint32_t slot, uint32_t part) {
    for (const Record& r : parts(inv, gun, true)) if (r.slot() == slot && r.item() == part) return true;
    return false;
}
// the part fitted in this slot, 0 when it is empty
inline uint32_t fitted(int inv, Guid gun, uint32_t slot) {
    for (const Record& r : parts(inv, gun)) if (r.slot() == slot && r.fitted()) return r.item();
    return 0;
}

// ---- the code of the game, 1.0.2.1
inline uint64_t g_base = 0;
struct Code { uint32_t at; uint8_t bytes[12]; };
constexpr Code kCode[] = {
    {0x00129270, {0x48, 0x89, 0xD0, 0x48, 0x85, 0xD2, 0x74, 0x0A, 0x89, 0xCA, 0x48, 0x89}},
    {0x050AB0D0, {0x48, 0x83, 0xEC, 0x28, 0xE8, 0x17, 0x00, 0x00, 0x00, 0x48, 0x85, 0xC0}},
    {0x0526E340, {0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8, 0x86, 0x8F, 0x1C, 0xFB, 0x48, 0x85}},
    {0x02EC2410, {0x48, 0x83, 0xEC, 0x28, 0x89, 0xD0, 0x48, 0x8D, 0x54, 0x24, 0x27, 0x44}},
    {0x008F8C70, {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81}},
    {0x02EBA520, {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81, 0xEC, 0x48}},
    {0x015A4F20, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x18, 0x02, 0x00, 0x00}},
    {0x00BFE920, {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48}},
    {0x00DAABA0, {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x89, 0xD6, 0x49, 0x8B}},
    {0x04D9C130, {0xE9, 0x1B, 0x00, 0x00, 0x00, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}},
    {0x02EC48AE, {0xC5, 0xF8, 0x28, 0x05, 0x4A, 0x20, 0xCF, 0x07, 0x48, 0x8D, 0x4C, 0x24}},
    {0x011FC939, {0x8B, 0x05, 0x41, 0x04, 0x94, 0x09, 0x89, 0x02, 0xC3, 0xCC, 0xCC, 0xCC}},
    // the add request, which takes a part beside the one already in the slot
    {0x00B44D50, {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x8D, 0xB1, 0x00, 0x78}},
    {0x05A76220, {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC}},
    {0x03EA46A0, {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x50, 0x8B, 0x01, 0x48, 0x8D, 0x5C}},
    {0x03EA4B70, {0x48, 0x83, 0xEC, 0x28, 0x89, 0xCA, 0xB1, 0x01, 0xE8, 0xA3, 0x13, 0x01}},
    {0x055DB994, {0x45, 0x33, 0xC0, 0x33, 0xC9, 0x41, 0x8D, 0x50, 0x02, 0xE9, 0x52, 0x1B}},
    {0x0583D700, {0xE9, 0xAB, 0x3A, 0x2D, 0xFC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}},
    {0x01B111B0, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x18, 0x02, 0x00, 0x00}},
    {0x00004B40, {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x28}},
    {0x04D9DAB0, {0x48, 0x8B, 0x01, 0xFF, 0x49, 0x10, 0x75, 0x2A, 0x49, 0xB8, 0x00, 0x00}},
    {0x04AA146A, {0x48, 0x8B, 0x0D, 0x67, 0x17, 0xE8, 0x05, 0xE8, 0xDA, 0x38, 0x0A, 0xFC}},
    {0x03C04879, {0x48, 0x8D, 0x0D, 0x60, 0xFC, 0xEC, 0x06, 0x48, 0x83, 0xC4, 0x30, 0x5E}},
    // what the character holds in each hand and on the back
    {0x050E1520, {0x89, 0xC8, 0x25, 0x00, 0x00, 0x3E, 0x00, 0x3D, 0x00, 0x00, 0x06, 0x00}},
};
// Use the very same host as scriptRegister. Resolve in DllMain, call only on the script thread.
struct GameImage {
    void* (*getBase)() = nullptr;
    bool bridge = false;
    template<class Resolve> void bind(const Resolve& from, bool isBridge) {
        bridge = isBridge;
        from(getBase, "getGameBase");
    }
    uint64_t resolve() const {
        if (getBase) {
            if (void* base = getBase()) return reinterpret_cast<uint64_t>(base);
        }
        // VISEGBAS is a legacy bridge extension, not a game native in standalone ViceHook.
        return bridge ? invoke_native(kGameBase) : 0;
    }
};
inline bool start(Call call, Log log, GameImage image) {
    g_call = call; g_log = log;
    g_base = image.resolve();
    if (!g_base) {
        say("montage: game base unavailable (host=%s, getGameBase=%s)",
            image.bridge ? "VISE bridge" : "standalone", image.getBase ? "null" : "missing");
        return false;
    }
    for (const Code& c : kCode) {
        uint8_t now[12]; SIZE_T n = 0;
        if (!ReadProcessMemory(GetCurrentProcess(), (void*)(g_base + c.at), now, sizeof now, &n) || n != sizeof now) {
            say("montage: game code unreadable at %08X", c.at);
            g_base = 0;
            return false;
        }
        if (memcmp(now, c.bytes, sizeof now)) {
            say("montage: unexpected game code at %08X", c.at);
            g_base = 0;
            return false;
        }
    }
    return true;
}
// Legacy bench callers use only the VISE native.
inline bool start(Call call, Log log) { return start(call, log, {nullptr, true}); }
template <class F> F at(uint64_t rva) { return (F)(g_base + rva); }
template <class T> T peek(uint64_t from) {
    T v{}; SIZE_T n = 0;
    return from >= 0x10000 && ReadProcessMemory(GetCurrentProcess(), (void*)from, &v, sizeof v, &n) && n == sizeof v ? v : T{};
}

struct alignas(16) Places { uint32_t capacity, count; uint8_t* data; uint8_t own[4 * 0x38]; };
struct AddRequest {
    uint32_t reason = 0xE4DF46D5, reserved[6] = {}, item = 0;
    int32_t quantity = 1;
    uint32_t parent[4] = {}, slot = 0, flags = 0, options = 0;
    uint64_t extra = 0;
};
static_assert(offsetof(AddRequest, parent) == 0x24 && offsetof(AddRequest, slot) == 0x34 && offsetof(AddRequest, extra) == 0x40);
// a guid as the slot search writes it: the two words of each half the other way round
inline uint64_t turned(uint64_t v) { return (v << 32) | (v >> 32); }

// The bodies hold no object to destroy and are called through __try, so a wrong call ends the trial, not the game.
inline uint64_t query_of(const Ped* ped) {
    const uint64_t entity = at<uint64_t (*)(const Ped*)>(0x0526E340)(ped);
    const uint32_t handle = entity ? *(uint32_t*)(entity + 0x9C) : 0;
    const uint64_t inv = handle ? at<uint64_t (*)(uint32_t)>(0x050AB0D0)(handle) : 0;
    if (!inv || !at<uint32_t (*)(uint32_t, uint64_t)>(0x00129270)(*(uint32_t*)(inv + 0x0C), *(uint64_t*)(inv + 0x10))) return 0;
    return *(uint64_t*)(inv + 0x198);
}
// the places the game offers for `item`; returns how many were copied
inline int search(uint64_t query, uint32_t item, uint8_t (*out)[0x38], int most) {
    Places p; p.capacity = 4; p.count = 0; p.data = p.own;
    const bool found = at<uint8_t (*)(uint64_t, uint32_t, int64_t, Places*, void*, void*)>(0x008F8C70)(query, item, 1, &p, nullptr, nullptr);
    int n = 0;
    for (uint32_t k = 0; found && p.data && k < p.count && n < most; ++k) memcpy(out[n++], p.data + 0x38 * k, 0x38);
    if (p.data && p.data != p.own) at<void (*)(void*)>(0x04D9C130)(p.data);
    return n;
}
// a purchase without money: 0 taken, 3 nothing taken
inline int buy(uint64_t query, uint32_t item, const uint8_t* place) {
    constexpr uint32_t reason = 0xBC9403C8;
    const uint32_t none = *at<uint32_t*>(0x0AB3CD80);
    uint32_t transaction = none, slot;
    memcpy(&slot, place + 0x30, 4);
    uint64_t tx = at<uint64_t (*)(uint64_t, uint32_t, uint8_t, uint32_t)>(0x02EC2410)(query, reason, 0, 0);
    if (!tx) return 2;
    alignas(16) uint8_t change[0x200] = {}, id[16], where[0x40] = {};
    memcpy(id, at<void*>(0x0ABB6900), 16);
    memcpy(where, place, 0x38);
    at<void (*)(void*, uint32_t, int64_t, const uint8_t*, uint32_t, uint8_t, uint32_t, const uint8_t*, uint64_t, uint8_t)>(0x02EBA520)(change, item, 1, where, slot, 0, reason, id, 0, 1);
    at<void (*)(uint64_t, void*, uint8_t)>(0x015A4F20)(tx, change, 0);
    at<void (*)(void*)>(0x00BFE920)(change);
    if (*(uint32_t*)(tx + 0x16C)) at<void (*)(uint64_t, uint32_t*, uint64_t*)>(0x00DAABA0)(query, &transaction, &tx);
    else (*(void (***)(uint64_t, uint32_t))tx)[3](tx, 1);
    return transaction != none ? 0 : 3;
}
inline int add_beside(int inv, uint32_t item, const Guid* owner, uint32_t slot) {
    void* mutex = at<void*>(0x0AAD44E0);
    at<void (*)(void*)>(0x00004B40)(mutex);
    int result = 1;
    void* manager = *at<void**>(0x0A922BD8);
    void* list = manager ? at<void* (*)(void*, int)>(0x00B44D50)(manager, inv) : nullptr;
    AddRequest q;
    if (list && at<bool (*)(uint32_t)>(0x03EA4B70)(q.reason)) {
        memcpy(q.parent, owner, 16);
        q.item = item; q.slot = slot;
        alignas(16) uint8_t request[0x200] = {};
        at<void (*)(void*)>(0x05A76220)(request);
        at<void (*)(const AddRequest*, void*)>(0x03EA46A0)(&q, request);
        at<void (*)()>(0x055DB994)();
        const uint32_t none = *at<uint32_t*>(0x0AB3CD80);
        uint32_t id = none;
        at<void (*)(void*, uint32_t*, const void*, bool)>(0x0583D700)(list, &id, request, false);
        at<void (*)(void*)>(0x00BFE920)(request);
        result = id == none ? 1 : 0;
    }
    at<void (*)(void*)>(0x04D9DAB0)(mutex);
    return result;
}
inline uint64_t equipment_of(const Ped* ped) {
    const uint64_t entity = at<uint64_t (*)(const Ped*)>(0x0526E340)(ped);
    const uint32_t handle = entity ? *(uint32_t*)(entity + 0x9C) : 0;
    return handle ? at<uint64_t (*)(uint32_t)>(0x050E1520)(handle) : 0;
}
inline bool g_fault = false; // a call failed: nothing more is tried in this game
#define MONTAGE_GUARDED(call, failed) __try { return call; } __except (EXCEPTION_EXECUTE_HANDLER) { g_fault = true; return failed; }
MONTAGE_APART inline uint64_t safe_query(uint64_t (*volatile f)(const Ped*), const Ped* p) { MONTAGE_GUARDED(f(p), 0) }
MONTAGE_APART inline int safe_search(int (*volatile f)(uint64_t, uint32_t, uint8_t (*)[0x38], int), uint64_t q, uint32_t item, uint8_t (*out)[0x38], int most) { MONTAGE_GUARDED(f(q, item, out, most), -1) }
MONTAGE_APART inline int safe_buy(int (*volatile f)(uint64_t, uint32_t, const uint8_t*), uint64_t q, uint32_t item, const uint8_t* place) { MONTAGE_GUARDED(f(q, item, place), 9) }
MONTAGE_APART inline int safe_add(int (*volatile f)(int, uint32_t, const Guid*, uint32_t), int inv, uint32_t item, const Guid* owner, uint32_t slot) { MONTAGE_GUARDED(f(inv, item, owner, slot), 9) }

inline void equip(int inv, Guid g, bool on, uint32_t slot) {
    alignas(16) uint64_t a[4] = {g.a, g.b, 0, 0};
    invoke_native(kEquip, inv, (void*)a, on, slot);
}
// The copy of the gun that is really in the right hand. The memory keeps its guid with the two words of each half the
// other way round, so both ways are asked to the inventory.
inline bool in_hand(Ped p, Record& out) {
    if (!g_base || g_fault) return false;
    alignas(16) const Ped ref = p;
    const uint64_t equipment = safe_query(equipment_of, &ref), owner = equipment ? peek<uint64_t>(equipment + 0x10) : 0;
    const uint64_t held = owner ? peek<uint64_t>(owner + 0x88 + 8) : 0;
    if (!held) return false;
    const Guid raw = peek<Guid>(held);
    const uint32_t weapon = peek<uint32_t>(held + 0x28);
    const int inv = inventory(p);
    for (const Guid g : {Guid{turned(raw.a), turned(raw.b)}, raw})
        if (read(inv, g, out) && out.item() == weapon) return true;
    return false;
}

// Every gun the character has on them, in hand or on the back: `out` gets those the inventory knows. `tell` writes what the
// memory holds, for a trial where the hand cannot be read.
inline void on_body(Ped p, std::vector<Record>& out, bool tell = false) {
    out.clear();
    if (!g_base || g_fault) { if (tell) say("  porte : base %d, appel refuse %d", g_base != 0, g_fault); return; }
    alignas(16) const Ped ref = p;
    const uint64_t equipment = safe_query(equipment_of, &ref), owner = equipment ? peek<uint64_t>(equipment + 0x10) : 0;
    const int inv = inventory(p);
    if (tell) say("  porte : equipement %d, porteur %d, inventaire %08X, appel refuse %d, arme choisie %08X", equipment != 0, owner != 0, (uint32_t)inv, g_fault, (uint32_t)invoke_native(kHeld, p));
    // Six places de 0x28 octets : l'arme qui arrive, celle qui y est, puis l'attache et des donnees sans arme. La sixieme est la seconde
    // arme longue. Lues jusqu'au 30/12/2026 : 24 cases d'affilee, donc jamais la sixieme place.
    Guid last{};
    for (int i = 0; owner && i < 30; i += i % 5 ? 4 : 1) {
        if (i % 5 == 0) last = {};
        const uint64_t held = peek<uint64_t>(owner + 0x88 + 8 * i);
        if (!held) continue;
        const Guid raw = peek<Guid>(held);
        if (!(raw.a | raw.b) || raw == last) continue; // la meme arme dans les deux cases d'une place : une seule lecture
        const uint32_t item = peek<uint32_t>(held + 0x28);
        if (!item) continue;
        last = raw;
        Record r;
        bool known = false;
        for (const Guid g : {Guid{turned(raw.a), turned(raw.b)}, raw}) if (!known && read(inv, g, r) && r.item() == item) known = true;
        if (tell) say("  porte : place %d objet %08X guid %016llX %016llX, inventaire %d", i, item, (unsigned long long)raw.a, (unsigned long long)raw.b, known);
        if (known) out.push_back(r);
    }
}

// Is this part on the gun in hand? 1 yes, 0 no, -1 cannot be read. Part 0: is the slot empty?
inline int state_of(Ped p, uint32_t slot, uint32_t part) {
    Record r;
    return in_hand(p, r) ? fitted(inventory(p), r.guid(), slot) == part : -1;
}

struct Job {
    enum State { idle, search_place, wait_part, wait_mark, bare, back, check, done, failed } state = idle;
    const char* why = "";      // when failed
    bool redraw = true;        // the gun is put away and drawn again: the game then builds what it shows from its parts
    Guid gun, owner, piece;
    uint32_t weapon = 0, slot = 0, part = 0;
    int copies = 0;            // guns dressed: 2 when the game drew another copy after the first
    uint64_t since = 0;
    bool only_bought = false;  // a part never bought for this gun is refused, never given
    bool stored = false;       // the caller named the copy: the hands are left alone

    bool over() const { return state == idle || state == done || state == failed; }
    void start(uint32_t the_slot, uint32_t the_part, const Guid* copy = nullptr) {
        slot = the_slot; part = the_part; copies = 0; why = "";
        stored = copy != nullptr;
        if (stored) gun = *copy;
        go(search_place, 0);
    }
    // the gun in hand is put away and drawn again, once, after several parts fitted with redraw off
    void show_again(Guid the_gun, uint32_t the_weapon) { gun = the_gun; weapon = the_weapon; slot = part = 0; copies = 4; why = ""; stored = false; go(bare, 0); }
    State step(Ped p, uint64_t now) {
        if (over()) return state;
        if (g_fault) return fail("appel refuse par le jeu");
        const int inv = inventory(p);
        switch (state) {
        case search_place: {
            Record r;
            if (stored ? !read(inv, gun, r) : !in_hand(p, r)) return fail(stored ? "exemplaire non trouve" : "arme en main non trouvee");
            gun = r.guid(); weapon = r.item(); ++copies;
            if (!part) { clear(inv, Guid{}); return go(redraw && !stored ? bare : done, now); }
            return ask(p, inv, r, now);
        }
        case wait_part:
            if (Record r; mine(inv, r)) return mark(inv, r, now);
            return now - since > 3000 ? fail("piece non ajoutee") : state;
        case wait_mark:
            if (Record r; !read(inv, piece, r) || !r.fitted()) return now - since > 1500 ? fail("piece ajoutee, non montee") : state;
            clear(inv, piece);
            return go(redraw && !stored ? bare : done, now);
        case bare:
            if (now - since < 50) return state;
            invoke_native(kTake, p, kBareHands, true, 0, false, false, 0);
            return go(back, now);
        case back:
            // des que le jeu dit les mains vides : l'arme ne reste plus 0,4 s absente
            if (now - since < ((uint32_t)invoke_native(kHeld, p) == kBareHands ? 120u : 400u)) return state;
            invoke_native(kTake, p, weapon, true, 0, false, false, 0);
            return go(check, now);
        case check: {
            if (now - since < 400) return state;
            Record r;
            if ((uint32_t)invoke_native(kHeld, p) != weapon || !in_hand(p, r)) {
                if (now - since > 4000) return fail("arme non reprise en main");
                return state;
            }
            // several copies: the game may have drawn another one, which is then dressed too
            if (slot && !(r.guid() == gun) && fitted(inv, r.guid(), slot) != part) {
                if (copies >= 4) return fail("le jeu change d'exemplaire a chaque fois");
                say("montage : le jeu a sorti un autre exemplaire de %08X", weapon);
                return go(search_place, now);
            }
            gun = r.guid();
            return go(done, now);
        }
        default: return state;
        }
    }

private:
    State go(State s, uint64_t now) { since = now; return state = s; }
    State fail(const char* text) { why = text; return state = failed; }
    // the part under its owner, the fitted one first
    bool mine(int inv, Record& out) const {
        Record r, c; bool found = false;
        if (!read(inv, owner, r)) return false;
        for (uint32_t i = 0; i < r.kids() && i < 256; ++i)
            if (child(inv, owner, i, c) && c.item() == part && c.slot() == slot && (!found || c.fitted())) out = c, found = true;
        return found;
    }
    // one part a slot: the others come off, and stay in the inventory
    void clear(int inv, Guid keep) const {
        for (const Record& r : parts(inv, gun)) if (r.slot() == slot && r.fitted() && !(r.guid() == keep)) equip(inv, r.guid(), false, 0);
    }
    State mark(int inv, const Record& r, uint64_t now) {
        piece = r.guid();
        if (!r.fitted()) equip(inv, piece, true, slot);
        return go(wait_mark, now);
    }
    State ask(Ped p, int inv, const Record& self, uint64_t now) {
        // already under this gun, wherever the game put it: used as it is, never bought again
        const Record* there = nullptr;
        std::vector<Record> under = parts(inv, gun);
        for (const Record& r : under) if (r.item() == part && r.slot() == slot && (!there || r.fitted())) there = &r;
        if (there) { owner = there->parent(); return mark(inv, *there, now); }
        if (only_bought && !bought(inv, gun, slot, part)) return fail("piece non achetee pour cette arme");
        alignas(16) const Ped ref = p;
        const uint64_t query = safe_query(query_of, &ref);
        if (g_fault || !query) return fail("inventaire du jeu non trouve");
        uint8_t place[64][0x38];
        const int n = safe_search(search, query, part, place, 64);
        if (n < 0) return fail("recherche des places en echec");
        if (!n) return fail("aucune place offerte");
        std::vector<Record> all = parts(inv, gun);
        all.push_back(self);
        int pick = -1; int64_t room = 0; bool worn = false;
        for (int i = 0; i < n; ++i) {
            uint32_t s; int64_t fits; Guid o;
            memcpy(&o, place[i], 16); memcpy(&s, place[i] + 0x30, 4); memcpy(&fits, place[i] + 0x20, 8);
            if (s != slot) continue;
            const Guid t{turned(o.a), turned(o.b)};
            for (const Record& r : all) {
                if (!(r.guid() == t)) continue;
                const bool on = r.fitted() || t == gun; // rather a part that is on the gun than one put away
                if (pick < 0 || on > worn || (on == worn && fits > room)) pick = i, room = fits, worn = on, owner = t;
            }
        }
        if (pick < 0) { say("montage : %d place(s) offerte(s), aucune sur cet exemplaire", n); return fail("aucune place sur cette arme"); }
        if (Record r; mine(inv, r)) return mark(inv, r, now); // already bought
        int r = room > 0 ? safe_buy(buy, query, part, place[pick]) : 6;
        if (r == 3 || r == 6) r = safe_add(add_beside, inv, part, &owner, slot); // the slot is taken: beside what it holds
        if (r) return fail("ajout refuse par le jeu");
        return go(wait_part, now);
    }
};
} // namespace montage
#undef MONTAGE_GUARDED
#undef MONTAGE_APART
