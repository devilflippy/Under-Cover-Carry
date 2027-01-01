// UnderCoverCarry : les touches de la roue, lues dans UnderCoverCarry.ini. Une action peut avoir plusieurs touches, separees par des virgules.
// « auto » : la touche a la place du A ou du E d'un clavier AZERTY, donc Q et E sur un clavier QWERTY.
#pragma once
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "manette.hpp"
#include "settings.hpp"

namespace touches {
enum Action { tenir, ouvrir, precedent, suivant, dissimuler, valider, silencieux, lampe, fermer, derniere, preset1, preset2, preset3, objets, kActions };
constexpr int kWheelUp = 0x101, kWheelDown = 0x102;
struct Default { const char* key; const char* value; };
constexpr Default kDefaults[kActions] = {
    {"OpenWheel", "Tab"}, {"OpenCustomize", "Mouse1"}, {"PreviousSlot", "None"}, {"NextSlot", "None"}, {"Conceal", "B"},
    {"Confirm", "Space"}, {"Suppressor", "R"}, {"Flashlight", "Up"}, {"Close", "Ctrl, Esc"},
    {"RestorePart", "F"}, {"Preset1", "1"}, {"Preset2", "2"}, {"Preset3", "3"}, {"Items", "Mouse2"}};
// La manette, [Controller]. OpenWheel, OpenCustomize, Suppressor, Flashlight et Close sont ceux du jeu : les changer ici ne les change pas dans le jeu.
constexpr const char* kPad[kActions] = {"LB", "RT", "None", "None", "DpadDown", "A", "X", "DpadUp", "B", "DpadDown", "Y", "None", "None", "RB"};
struct Name { const char* name; int vk; const char* shown; };
constexpr Name kNames[] = { // plusieurs noms pour une touche : le premier sert a l'affichage
    {"Mouse1", VK_LBUTTON, "Left click"}, {"Mouse2", VK_RBUTTON, "Right click"}, {"Mouse3", VK_MBUTTON, "Middle click"}, {"Mouse4", VK_XBUTTON1, "Mouse 4"},
    {"Mouse5", VK_XBUTTON2, "Mouse 5"}, {"MoletteHaut", kWheelUp, "Wheel up"}, {"MoletteBas", kWheelDown, "Wheel down"},
    {"WheelUp", kWheelUp, ""}, {"WheelDown", kWheelDown, ""}, {"Tab", VK_TAB, "Tab"}, {"Ctrl", VK_CONTROL, "Ctrl"}, {"Shift", VK_SHIFT, "Shift"}, {"Maj", VK_SHIFT, ""},
    {"Alt", VK_MENU, "Alt"}, {"Echap", VK_ESCAPE, "Esc"}, {"Esc", VK_ESCAPE, ""}, {"Espace", VK_SPACE, "Space"}, {"Space", VK_SPACE, ""},
    {"Entree", VK_RETURN, "Enter"}, {"Enter", VK_RETURN, ""}, {"Retour", VK_BACK, "Backspace"}, {"Backspace", VK_BACK, ""}, {"Haut", VK_UP, "Up"}, {"Up", VK_UP, ""},
    {"Bas", VK_DOWN, "Down"}, {"Down", VK_DOWN, ""}, {"Gauche", VK_LEFT, "Left"}, {"Left", VK_LEFT, ""}, {"Droite", VK_RIGHT, "Right"}, {"Right", VK_RIGHT, ""},
    {"Verrmaj", VK_CAPITAL, "Caps"}, {"CapsLock", VK_CAPITAL, ""}, {"Suppr", VK_DELETE, "Del"}, {"Delete", VK_DELETE, ""}, {"Inser", VK_INSERT, "Ins"}, {"Insert", VK_INSERT, ""}};

inline int code(const char* s) {
    for (const Name& n : kNames) if (!_stricmp(n.name, s)) return n.vk;
    const char c = (char)toupper((unsigned char)s[0]);
    if (!s[1] && ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) return c;
    int f = 0, used = 0;
    if (c == 'F' && sscanf(s + 1, "%d%n", &f, &used) == 1 && !s[1 + used] && f >= 1 && f <= 24) return VK_F1 + f - 1;
    return 0;
}
inline std::string shown(int vk) {
    for (const Name& n : kNames) if (n.vk == vk && n.shown[0]) return n.shown;
    char t[8];
    if (vk >= VK_F1 && vk <= VK_F24) { snprintf(t, sizeof t, "F%d", vk - VK_F1 + 1); return t; }
    return std::string(1, (char)vk);
}
// Typed in the menu: every word must be a key or a button, or None or auto.
inline bool known(const std::string& typed, bool pad) {
    char copy[128]; snprintf(copy, sizeof copy, "%s", typed.c_str());
    int words = 0;
    for (char* p = strtok(copy, ", \t"); p; p = strtok(nullptr, ", \t"), ++words)
        if (_stricmp(p, "None") && (pad ? !manette::code(p) : !code(p) && _stricmp(p, "auto"))) return false;
    return words > 0;
}
struct Keys {
    std::vector<int> of[kActions];
    std::vector<int> pad[kActions];
    bool on_pad = false;      // la manette a servi en dernier : la page montre ses boutons
    const std::vector<int>& now(int action) const { return on_pad ? pad[action] : of[action]; }
    void set_pad(int action, const char* text) {
        pad[action].clear();
        char copy[128]; snprintf(copy, sizeof copy, "%s", text);
        if (char* c = strchr(copy, ';')) *c = 0;
        bool none = false;
        for (char* p = strtok(copy, ", \t"); p; p = strtok(nullptr, ", \t")) {
            if (!_stricmp(p, "Aucune") || !_stricmp(p, "None")) none = true;
            else if (const int c = manette::code(p)) pad[action].push_back(c);
            else refused += std::string(" manette ") + kDefaults[action].key + "=" + p;
        }
        if (pad[action].empty() && !none && strcmp(text, kPad[action])) set_pad(action, kPad[action]);
    }
    std::string refused;      // ce qui n'a pas ete compris, pour le journal
    void set(int action, const char* text, HKL layout) {
        of[action].clear();
        char copy[128]; snprintf(copy, sizeof copy, "%s", text);
        if (char* c = strchr(copy, ';')) *c = 0;
        for (char* p = strtok(copy, ", \t"); p; p = strtok(nullptr, ", \t")) {
            int vk = code(p);
            if (!_stricmp(p, "Aucune") || !_stricmp(p, "None")) { of[action].clear(); return; }
            const bool before = action == precedent;
            if (!_stricmp(p, "auto") && (before || action == suivant)) {
                vk = (int)MapVirtualKeyExW(before ? 0x10 : 0x12, MAPVK_VSC_TO_VK_EX, layout); // la place, pas la lettre
                if (!vk) vk = before ? 'A' : 'E';
            }
            if (vk) of[action].push_back(vk); else refused += std::string(" ") + kDefaults[action].key + "=" + p;
        }
        if (of[action].empty() && strcmp(text, kDefaults[action].value)) set(action, kDefaults[action].value, layout); // jamais sans touche
    }
    void load(const char* ini, HKL layout) {
        refused.clear();
        for (int i = 0; i < kActions; ++i) {
            const auto read = [&](const char* section, const char* usual) { // an action this mod does not offer keeps its usual key
                const std::string v = settings::text(ini, section, kDefaults[i].key);
                return v.empty() ? std::string(usual) : v;
            };
            set(i, read("Keyboard", kDefaults[i].value).c_str(), layout);
            set_pad(i, read("Controller", kPad[i]).c_str());
        }
    }
    std::string first(int action) const { return of[action].empty() ? "" : shown(of[action][0]); }
};
} // namespace touches
