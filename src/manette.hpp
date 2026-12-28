// UnderCoverCarry : la manette de la page. ViceHook rend l'etat de toutes les manettes que Vodka voit : Xbox (XInput) et PlayStation (SDL 3),
// avec les memes noms de boutons (A = croix, B = rond). Les boutons prennent ici les codes VK_GAMEPAD_* de Windows.
#pragma once
#include <windows.h>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace manette {
enum Code { A = 0xC3, B, X, Y, RB, LB, LT, RT, Up, Down, Left, Right, Menu, View, LS, RS, kEnd };
struct Name { const char* name; int code; };
constexpr Name kNames[] = {{"A", A}, {"B", B}, {"X", X}, {"Y", Y}, {"LB", LB}, {"RB", RB}, {"LT", LT}, {"RT", RT}, {"LS", LS}, {"RS", RS},
    {"Croix", A}, {"Rond", B}, {"Carre", X}, {"Triangle", Y}, {"Cross", A}, {"Circle", B}, {"Square", X}, {"L1", LB}, {"R1", RB}, {"L2", LT}, {"R2", RT}, {"L3", LS}, {"R3", RS},
    {"FlecheHaut", Up}, {"FlecheBas", Down}, {"FlecheGauche", Left}, {"FlecheDroite", Right}, {"DpadUp", Up}, {"DpadDown", Down}, {"DpadLeft", Left}, {"DpadRight", Right},
    {"Menu", Menu}, {"Options", Menu}, {"View", View}, {"Share", View}, {"Create", View}};
inline int code(const char* s) { for (const Name& n : kNames) if (!_stricmp(n.name, s)) return n.code; return 0; }
inline bool is(int vk) { return vk >= A && vk < kEnd; }

struct Raw { WORD buttons; BYTE lt, rt; SHORT lx, ly, rx, ry; }; // VhPad
struct Pad {
    uint32_t held = 0;       // un bit par bouton, depuis A
    float x = 0, y = 0;      // stick droit, y vers le bas ; 0 au repos
    bool there = false;
    bool moved = false;      // un bouton enfonce ou un stick pousse depuis la derniere lecture
    bool down(int vk) const { return is(vk) && held >> (vk - A) & 1; }
    void read(const Raw* r) {
        const uint32_t was = held; const bool pushed = x != 0 || y != 0;
        held = 0; x = y = 0; moved = false; there = r != nullptr;
        if (!r) return;
        constexpr struct { WORD bit; int code; } kBits[] = {{0x1000, A}, {0x2000, B}, {0x4000, X}, {0x8000, Y}, {0x0100, LB}, {0x0200, RB}, {0x0001, Up}, {0x0002, Down},
            {0x0004, Left}, {0x0008, Right}, {0x0010, Menu}, {0x0020, View}, {0x0040, LS}, {0x0080, RS}};
        for (const auto& b : kBits) if (r->buttons & b.bit) held |= 1u << (b.code - A);
        // gachettes : enfoncees a 40 %, relachees a 25 %, pour ne pas trembler au bord
        const auto trigger = [&](int code, BYTE v) { if (v > (was >> (code - A) & 1 ? 64 : 102)) held |= 1u << (code - A); };
        trigger(LT, r->lt); trigger(RT, r->rt);
        const float sx = r->rx / 32767.f, sy = -r->ry / 32767.f, d = std::sqrt(sx * sx + sy * sy);
        if (d > .45f) { const float k = std::fmin(d, 1.f) / d; x = sx * k; y = sy * k; }
        moved = (held & ~was) || ((x != 0 || y != 0) && !pushed);
    }
};
} // namespace manette
