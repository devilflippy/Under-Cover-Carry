// Same logical controls as Quick Mount Wheel. No button suppression or HID writes.
// Poll once per script tick. A single physical press can arrive via two paths.
#pragma once
#include "manette.hpp"
#include <array>
#include <cstdlib>

namespace manette {
enum class Sony { none, dualSense, dualShock4 };
inline Sony model(DWORD vendor, DWORD product) {
    if (vendor != 0x054c) return Sony::none;
    if (product == 0x0ce6 || product == 0x0df2) return Sony::dualSense;
    if (product == 0x05c4 || product == 0x09cc || product == 0x0ba0) return Sony::dualShock4;
    return Sony::none;
}

// Decode just the controller state. The original, including Bluetooth CRC, stays untouched.
inline bool decode(Sony type, const uint8_t* b, DWORD n, Raw& out) {
    out = {};
    if (!b || n < 10 || type == Sony::none) return false;
    // A single ReadFile may contain two consecutive USB reports. Use the
    // newest state, never the compact Bluetooth offsets for a USB batch.
    if (n == 128 && b[0] == 1) {
        if (b[64] != 1) return false;
        b += 64;
        n = 64;
    }
    const bool sense = type == Sony::dualSense;
    const uint8_t *axes, *keys, *triggers;
    if (sense && ((b[0] == 1 && n == 64) || (b[0] == 0x31 && n >= 78))) {
        axes = b + (b[0] == 1 ? 1 : 2);
        keys = axes + 7;
        triggers = axes + 4;
    } else if (b[0] == 1 || (!sense && b[0] == 0x11 && n >= 78)) {
        // DS4 or the compact Bluetooth report. HID can pad a short report to 78 bytes.
        axes = b + (b[0] == 1 ? 1 : 3);
        keys = axes + 4;
        triggers = axes + 7;
    } else return false;
    const auto stick = [](uint8_t v, bool up) {
        const int s = ((int)v - 128) * 257;
        return (SHORT)std::fmax(-32767, std::fmin(32767, up ? -s : s));
    };
    out.lx = stick(axes[0], false); out.ly = stick(axes[1], true);
    out.rx = stick(axes[2], false); out.ry = stick(axes[3], true);
    out.lt = triggers[0]; out.rt = triggers[1];
    constexpr WORD directions[] = {1, 9, 8, 10, 2, 6, 4, 5};
    if (const int d = keys[0] & 15; d < 8) out.buttons |= directions[d];
    constexpr struct { int offset; uint8_t bit; WORD button; } buttons[] = {
        {0, 0x20, 0x1000}, {0, 0x40, 0x2000}, {0, 0x10, 0x4000}, {0, 0x80, 0x8000},
        {1, 0x01, 0x0100}, {1, 0x02, 0x0200}, {1, 0x20, 0x0010}, {1, 0x10, 0x0020},
        {1, 0x40, 0x0040}, {1, 0x80, 0x0080}};
    for (const auto& k : buttons) if (keys[k.offset] & k.bit) out.buttons |= k.button;
    return true;
}

enum class Symbols { automatic, xbox, ps };
inline Symbols symbols(const char* value) {
    if (!_strnicmp(value,"ps",2)) return Symbols::ps;
    if (!_strnicmp(value,"xbox",4)) return Symbols::xbox;
    return Symbols::automatic;
}
inline bool used(const Raw& r) {
    return r.buttons || r.lt > 60 || r.rt > 60 || std::abs(r.lx) > 12000 ||
           std::abs(r.ly) > 12000 || std::abs(r.rx) > 12000 || std::abs(r.ry) > 12000;
}
// Isolate the per-device dead zone check from the fixed-size selection loop.
__declspec(noinline) inline int activity(const Raw& sample) {
    if (sample.buttons) return 2;
    return used(sample) ? 1 : 0;
}
constexpr size_t sonyCount = 4;
using Samples = std::array<const Raw*, 1 + sonyCount>; // ViceHook, then individual PS readers
struct Controller {
    Pad pad{};
    Symbols style = Symbols::automatic;
    int source = -1;
    bool lost = false;
    bool playstation = false;
    // Keep the initiating device until release. Do not mix shoulders from one
    // pad with directions from another. One sample, one edge even on a mirror.
    void update(const Samples& inputs, int hostKind, bool keep) {
        lost = keep && source >= 0 && !inputs[source];
        if (lost) source = -1;
        else if (!keep || source < 0) {
            if (source >= 0 && !inputs[source]) source = -1;
            // Button chords take priority over an idle pad or a drifting stick.
            int best = 0;
            for (int i = 0; i < (int)inputs.size(); ++i) {
                if (!inputs[i]) continue;
                if (source < 0) source = i;
                const int score = activity(*inputs[i]);
                if (score && score >= best) { best = score; source = i; }
            }
        }
        pad.read(source < 0 ? nullptr : inputs[source]);
        playstation = style == Symbols::ps ||
            (style == Symbols::automatic && (source > 0 || (source == 0 && hostKind == 2)));
    }
};
} // namespace manette
