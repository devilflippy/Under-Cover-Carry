#pragma once
#include <cmath>
#include <initializer_list>
#include <vector>
#include "touches.hpp"
#include "words.hpp"

namespace dessin {
inline Words words;
inline void (*g_poly)(const float*, int, uint32_t);
inline void (*g_text)(const char*, float, float, float, uint32_t, int, int);
inline float (*g_width)(const char*, float, int); // largeur d'un texte dans une police, en fraction de la fenetre
inline float g_ratio = 16.f / 9.f;
constexpr uint32_t kWhite = 0xFFFFFFFF, kTeal = 0x2BF5D0FF, kGray = 0xA8A8ACFF, kDark = 0x24263AE6, kLine = 0xE8ECF070, kInk = 0x15151CFF;
constexpr float kPi = 3.1415927f, kWide = .176f, kHigh = .113f, kFoot = .030f, kCenter = -.0125f;
inline int g_font = 2; // Bahnschrift Bold Condensed, la plus proche de celle du jeu
inline float g_opacite = 1;                                // fondu de tout ce qui est dessine
inline float g_echelle = 1, g_ancreX = 0, g_ancreY = 0;     // reduction autour d'un point fixe
inline float sx(float x) { return .5f + (g_ancreX + (x - g_ancreX) * g_echelle) / g_ratio; }
inline float sy(float y) { return .5f + kCenter + g_ancreY + (y - g_ancreY) * g_echelle; }
inline uint32_t fondu(uint32_t c) { return (c & ~0xFFu) | (uint32_t)((c & 0xFF) * g_opacite + .5f); }

inline void shape(std::initializer_list<float> xy, float ox, float oy, uint32_t c, float k = 1) {
    float v[64]; int n = 0;
    for (auto it = xy.begin(); it != xy.end() && n < 64; n += 2) { const float x = *it++, y = *it++; v[n] = sx(ox + k * x); v[n + 1] = sy(oy + k * y); }
    g_poly(v, n / 2, fondu(c));
}
inline void box(float x, float y, float w, float h, uint32_t c) { shape({x, y, x + w, y, x + w, y + h, x, y + h}, 0, 0, c); }
inline void frame(float x, float y, float w, float h, float t, uint32_t c) {
    box(x, y, w, t, c); box(x, y + h - t, w, t, c); box(x, y + t, t, h - 2 * t, c); box(x + w - t, y + t, t, h - 2 * t, c);
}
inline void round_box(float x, float y, float w, float h, float r, uint32_t c) {
    float v[48]; int n = 0;
    const float cx[4] = {x + w - r, x + w - r, x + r, x + r}, cy[4] = {y + r, y + h - r, y + h - r, y + r};
    for (int q = 0; q < 4; ++q) for (int i = 0; i < 6; ++i) { const float a = kPi / 2 * (q + i / 5.f); v[n++] = sx(cx[q] + r * sinf(a)); v[n++] = sy(cy[q] - r * cosf(a)); }
    g_poly(v, n / 2, fondu(c));
}
inline void disc(float x, float y, float r, uint32_t c) { float v[96]; for (int i = 0; i < 48; ++i) v[2 * i] = sx(x + r * cosf(2 * kPi * i / 48)), v[2 * i + 1] = sy(y + r * sinf(2 * kPi * i / 48)); g_poly(v, 48, fondu(c)); }
inline void text(const char* s, float x, float y, float size, uint32_t c, int align = 1, bool edge = true) {
    c = fondu(c); size *= g_echelle;
    if (edge) for (int i = 0; i < 8; ++i) g_text(s, sx(x + .0016f * sinf(i * kPi / 4)), sy(y + .0016f * cosf(i * kPi / 4)), size, (kInk & ~0xFFu) | (c & 0xFF), align, g_font);
    g_text(s, sx(x), sy(y), size, c, align, g_font);
}
inline float width(const char* s, float size) { return g_width(s, size, g_font) * g_ratio; }
inline std::string capitals(std::string s) { // é, à, ç... comprises
    for (size_t i = 0; i < s.size(); ++i) {
        auto& c = (unsigned char&)s[i];
        if (c >= 'a' && c <= 'z') c -= 32;
        else if (c == 0xC3 && i + 1 < s.size()) { auto& d = (unsigned char&)s[++i]; if (d >= 0xA0 && d <= 0xBE && d != 0xB7) d -= 32; }
        else if ((c == 0xC4 || c == 0xC5) && i + 1 < s.size()) { // polonais et voisins : la minuscule suit la majuscule
            auto& d = (unsigned char&)s[++i];
            const int u = (c & 31) << 6 | (d & 63);
            const bool odd = (u >= 0x139 && u <= 0x148) || u >= 0x179; // ici la minuscule est paire
            if (u != 0x131 && u != 0x138 && u != 0x149 && u != 0x17F && (u & 1) == (odd ? 0 : 1)) { const int m = u - 1; c = (unsigned char)(0xC0 | m >> 6); d = (unsigned char)(0x80 | (m & 63)); }
        } else if ((c == 0xD0 || c == 0xD1) && i + 1 < s.size()) { // russe
            auto& d = (unsigned char&)s[++i];
            int u = (c & 31) << 6 | (d & 63);
            if (u >= 0x430 && u <= 0x44F) u -= 32; else if (u >= 0x450 && u <= 0x45F) u -= 80;
            c = (unsigned char)(0xC0 | u >> 6); d = (unsigned char)(0x80 | (u & 63));
        }
        else if (c >= 0xC0) while (i + 1 < s.size() && ((unsigned char)s[i + 1] & 0xC0) == 0x80) ++i;
    }
    return s;
}
// un texte ramene a la largeur donnee
inline void fit(const std::string& s, float x, float y, float size, float most, uint32_t c, bool edge = true) {
    const float w = width(s.c_str(), size), k = w > most ? most / w : 1;
    text(s.c_str(), x, y + size * (1 - k) / 2, size * k, c, 1, edge);
}

// Les endroits ou une ligne peut finir : apres une espace, ou entre deux caracteres chinois ou japonais (qui n'ont pas d'espaces).
inline std::vector<size_t> breaks(const std::string& s) {
    const auto code = [&](size_t i) { const auto b = [&](size_t k) { return k < s.size() ? (unsigned)(unsigned char)s[k] : 0u; }; return (b(i) & 0xF0) == 0xE0 ? (b(i) & 15) << 12 | (b(i + 1) & 63) << 6 | (b(i + 2) & 63) : b(i); };
    const auto ideogram = [](unsigned c) { return c >= 0x3041 && c <= 0x9FFF; };
    const auto tail = [](unsigned c) { // ne commence jamais une ligne : petits kana, signe de longue
        for (const unsigned x : {0x3041u, 0x3043u, 0x3045u, 0x3047u, 0x3049u, 0x3063u, 0x3083u, 0x3085u, 0x3087u, 0x30A1u, 0x30A3u, 0x30A5u, 0x30A7u, 0x30A9u, 0x30C3u, 0x30E3u, 0x30E5u, 0x30E7u, 0x30FCu}) if (c == x) return true;
        return false;
    };
    std::vector<size_t> out;
    for (size_t i = 1; i < s.size(); ++i) {
        if (((unsigned char)s[i] & 0xC0) == 0x80) continue;
        if (s[i - 1] == ' ') { out.push_back(i); continue; }
        size_t before = i - 1;
        while (before && ((unsigned char)s[before] & 0xC0) == 0x80) --before;
        const unsigned a = code(before), b = code(i);
        if (ideogram(b) && !tail(b) && (ideogram(a) || a == 0x3001 || a == 0x3002 || a >= 0xFF00)) out.push_back(i);
    }
    return out;
}
// Un texte sur le moins de lignes possible, de longueurs proches ; au-dela de « rows », la plus longue depasse et fit la reduit.
inline std::vector<std::string> wrap(const std::string& s, float size, float most, int rows) {
    const float all = width(s.c_str(), size);
    if (all <= most) return {s};
    auto cuts = breaks(s);
    cuts.push_back(s.size());
    const auto piece = [&](size_t a, size_t b) { while (b > a && s[b - 1] == ' ') --b; return s.substr(a, b - a); };
    const auto lay = [&](float room) { // remplit chaque ligne jusqu'a « room »
        std::vector<std::string> out; size_t from = 0, last = 0;
        for (const size_t c : cuts) {
            if (last > from && width(piece(from, c).c_str(), size) > room) out.push_back(piece(from, last)), from = last;
            last = c;
        }
        out.push_back(piece(from, s.size()));
        return out;
    };
    const int n = std::min(rows, std::max(2, (int)lay(most).size()));
    for (float room = all / n; room < all; room += most * .02f) if (auto out = lay(room); (int)out.size() <= n) return out;
    return {s};
}

inline bool g_playstation = false;
inline float pad_key(int vk, float right, float y, bool from_left) { // un bouton de manette, blanc comme les touches du jeu
    using namespace manette;
    const bool ps = g_playstation;
    if (vk >= A && vk <= Y) {
        const float r = .0140f, x = from_left ? right + r : right - r;
        disc(x, y, r, kWhite);
        const auto bar = [&](float x0, float y0, float x1, float y1) { // un trait epais
            const float dx = x1 - x0, dy = y1 - y0, l = std::sqrt(dx * dx + dy * dy), nx = -dy / l * .0011f, ny = dx / l * .0011f;
            shape({x0 + nx, y0 + ny, x1 + nx, y1 + ny, x1 - nx, y1 - ny, x0 - nx, y0 - ny}, x, y, kInk);
        };
        if (!ps) { const char t[2] = {"ABXY"[vk - A], 0}; text(t, x, y - .020f * .62f, .020f, kInk, 1, false); }
        else if (vk == A) bar(-.0062f, -.0062f, .0062f, .0062f), bar(-.0062f, .0062f, .0062f, -.0062f);
        else if (vk == B) disc(x, y, .0078f, kInk), disc(x, y, .0056f, kWhite);
        else if (vk == X) bar(-.0067f, -.0056f, .0067f, -.0056f), bar(-.0067f, .0056f, .0067f, .0056f), bar(-.0056f, -.0056f, -.0056f, .0056f), bar(.0056f, -.0056f, .0056f, .0056f);
        else bar(0, -.0080f, .0076f, .0050f), bar(0, -.0080f, -.0076f, .0050f), bar(-.0080f, .0050f, .0080f, .0050f);
        return 2 * r;
    }
    if (vk >= Up && vk <= Right) { // la croix, la branche voulue en rouge
        const float r = .0135f, a = .0046f, x = from_left ? right + r : right - r;
        box(x - a, y - r, 2 * a, 2 * r, kWhite); box(x - r, y - a, 2 * r, 2 * a, kWhite);
        const float l = r - a - .0008f, k = a - .0010f;
        const uint32_t red = 0xE0303CFF;
        if (vk == Up) box(x - k, y - r + .0010f, 2 * k, l, red); else if (vk == Down) box(x - k, y + a, 2 * k, l - .0002f, red);
        else if (vk == Left) box(x - r + .0010f, y - k, l, 2 * k, red); else box(x + a, y - k, l - .0002f, 2 * k, red);
        return 2 * r;
    }
    const char* s = vk == LB ? ps ? "L1" : "LB" : vk == RB ? ps ? "R1" : "RB" : vk == LT ? ps ? "L2" : "LT" : vk == RT ? ps ? "R2" : "RT" :
                    vk == LS ? ps ? "L3" : "LS" : vk == RS ? ps ? "R3" : "RS" : vk == Menu ? "≡" : "▭";
    const bool stick = vk == LS || vk == RS;
    const float w = stick ? .028f : .032f, x = from_left ? right : right - w;
    if (stick) disc(x + w / 2, y, w / 2, kWhite); else round_box(x, y - .012f, w, .024f, .0070f, kWhite);
    text(s, x + w / 2, y - .017f * .62f, .017f, kInk, 1, false);
    return w;
}
inline float key(int vk, float right, float y, bool from_left = false) {
    if (manette::is(vk)) return pad_key(vk, right, y, from_left);
    const bool mouse = vk == VK_LBUTTON || vk == VK_RBUTTON || vk == VK_MBUTTON || vk >= touches::kWheelUp;
    std::string s = vk == VK_UP ? "↑" : vk == VK_DOWN ? "↓" : vk == VK_LEFT ? "←" : vk == VK_RIGHT ? "→" : capitals(words.say(touches::shown(vk)));
    const float size = s.size() > 3 || (s.size() > 1 && (s[0] & 0x80) == 0) ? .013f : .020f;
    const float w = mouse ? .020f : std::max(.026f, width(s.c_str(), size) + .010f), x = from_left ? right : right - w;
    if (mouse) {
        round_box(x, y - .014f, w, .028f, .0098f, kWhite);
        const uint32_t red = 0xE0303CFF;
        if (vk == VK_LBUTTON) shape({.0015f, -.002f, .0015f, -.006f, .0040f, -.0105f, .0090f, -.0125f, .0090f, -.002f}, x, y, red);
        else if (vk == VK_RBUTTON) shape({.0185f, -.002f, .0185f, -.006f, .0160f, -.0105f, .0110f, -.0125f, .0110f, -.002f}, x, y, red);
        else round_box(x + .0075f, y - .010f, .005f, .010f, .0025f, red);
        box(x + .001f, y - .0015f, w - .002f, .0012f, kInk);
    } else {
        round_box(x, y - .014f, w, .028f, .0035f, kWhite);
        text(s.c_str(), x + w / 2, y - size * .62f, size, kInk, 1, false);
    }
    return w;
}

// Une touche dans la case : les trois quarts de la taille normale, moins si son nom est long.
inline void small_key(int vk, float right, float y) {
    float k = .75f;
    if (!manette::is(vk) && vk != VK_LBUTTON && vk != VK_RBUTTON && vk != VK_MBUTTON && vk < touches::kWheelUp) {
        const std::string s = capitals(words.say(touches::shown(vk)));
        if (s.size() > 1) k = std::min(k, .030f / (width(s.c_str(), s.size() > 3 ? .013f : .020f) + .010f));
    }
    g_echelle = k; g_ancreX = right; g_ancreY = y;
    key(vk, right, y);
    g_echelle = 1;
}
} // namespace dessin
