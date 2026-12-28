// UnderCoverCarry : les touches de la roue, lues dans UnderCoverCarry.ini. Une action peut avoir plusieurs touches, separees par des virgules.
// « auto » : la touche a la place du A ou du E d'un clavier AZERTY, donc Q et E sur un clavier QWERTY.
#pragma once
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "manette.hpp"

namespace touches {
enum Action { tenir, ouvrir, precedent, suivant, piece_avant, piece_apres, valider, silencieux, lampe, fermer, derniere, preset1, preset2, preset3, objets, kActions };
constexpr int kWheelUp = 0x101, kWheelDown = 0x102;
struct Default { const char* key; const char* value; };
constexpr Default kDefaults[kActions] = {
    {"Tenir", "Tab"}, {"Ouvrir", "Mouse1"}, {"Precedent", "Aucune"}, {"Suivant", "Aucune"}, {"PiecePrecedente", "auto"},
    {"PieceSuivante", "auto"}, {"Valider", "Espace"}, {"Silencieux", "R"}, {"Lampe", "Haut"}, {"Fermer", "Ctrl, Echap"},
    {"DernierePiece", "F"}, {"Prereglage1", "1"}, {"Prereglage2", "2"}, {"Prereglage3", "3"}, {"Objets", "Mouse2"}};
// La manette, [Manette]. Tenir, Ouvrir, Silencieux, Lampe et Fermer sont ceux du jeu : les changer ici ne les change pas dans le jeu.
constexpr const char* kPad[kActions] = {"LB", "RT", "Aucune", "Aucune", "DpadLeft", "DpadRight", "A", "X", "DpadUp", "B", "DpadDown", "Y", "Aucune", "Aucune", "RB"};
struct Name { const char* name; int vk; const char* shown; };
constexpr Name kNames[] = { // plusieurs noms pour une touche : le premier sert a l'affichage
    {"Mouse1", VK_LBUTTON, "Left click"}, {"Mouse2", VK_RBUTTON, "Right click"}, {"Mouse3", VK_MBUTTON, "Middle click"}, {"Mouse4", VK_XBUTTON1, "Mouse 4"},
    {"Mouse5", VK_XBUTTON2, "Mouse 5"}, {"MoletteHaut", kWheelUp, "Wheel up"}, {"MoletteBas", kWheelDown, "Wheel down"},
    {"WheelUp", kWheelUp, ""}, {"WheelDown", kWheelDown, ""}, {"Tab", VK_TAB, "Tab"}, {"Ctrl", VK_CONTROL, "Ctrl"}, {"Shift", VK_SHIFT, "Shift"}, {"Maj", VK_SHIFT, ""},
    {"Alt", VK_MENU, "Alt"}, {"Echap", VK_ESCAPE, "Esc"}, {"Esc", VK_ESCAPE, ""}, {"Espace", VK_SPACE, "Space"}, {"Space", VK_SPACE, ""},
    {"Entree", VK_RETURN, "Enter"}, {"Enter", VK_RETURN, ""}, {"Retour", VK_BACK, "Backspace"}, {"Backspace", VK_BACK, ""}, {"Haut", VK_UP, "Up"}, {"Up", VK_UP, ""},
    {"Bas", VK_DOWN, "Down"}, {"Down", VK_DOWN, ""}, {"Gauche", VK_LEFT, "Left"}, {"Left", VK_LEFT, ""}, {"Droite", VK_RIGHT, "Right"}, {"Right", VK_RIGHT, ""},
    {"Verrmaj", VK_CAPITAL, "Caps"}, {"CapsLock", VK_CAPITAL, ""}, {"Suppr", VK_DELETE, "Del"}, {"Delete", VK_DELETE, ""}, {"Inser", VK_INSERT, "Ins"}, {"Insert", VK_INSERT, ""}};

// Les raccourcis homonymes (Lampe, DernierePiece...) restent dans leurs propres sections.
struct OptionPath { const char *branch, *legacy, *key; };
inline constexpr OptionPath kPaths[] = {
    {"Options.Concealment", "Options", "Dissimulation"},
    {"Options.Concealment.Restrictions", "Options", "UneSeuleArme"},
    {"Options.Concealment.Restrictions", "Options", "VetementRequis"},
    {"Options.Concealment.Indicators", "Options", "RaccourcisDissimulation"},
    {"Options.Concealment.Indicators", "Options", "OeilBarre"},
    {"Options.Concealment.Trunk", "Options", "RappelCoffre"},
    {"Options.Concealment.Trunk", "Options", "RappelAnticipeCoffre"},
    {"Options.Display.FramePacing", "Options", "AntiClignotement"},
    {"Options.Controls.Controller", "Manette", "Active"},
};
// 0 ou 1. La nouvelle branche prime, avec repli sur les anciens fichiers.
inline bool option(const char* ini, const char* part, const char* name, bool usual) {
    char t[24]{};
    for (const auto& path : kPaths) if (!strcmp(path.key,name) && !strcmp(path.legacy,part)) {
        GetPrivateProfileStringA(path.branch, name, "", t, sizeof t, ini);
        break;
    }
    if (!*t) GetPrivateProfileStringA(part, name, "", t, sizeof t, ini);
    char* end = t; const long v = strtol(t, &end, 10);
    while (*end == ' ' || *end == '\t') ++end;
    return end == t || (*end && *end != ';') || (v != 0 && v != 1) ? usual : v == 1;
}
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
    bool mouse = true;        // la souris choisit l'emplacement
    std::string refused;      // ce qui n'a pas ete compris, pour le journal
    void set(int action, const char* text, HKL layout) {
        of[action].clear();
        char copy[128]; snprintf(copy, sizeof copy, "%s", text);
        if (char* c = strchr(copy, ';')) *c = 0;
        for (char* p = strtok(copy, ", \t"); p; p = strtok(nullptr, ", \t")) {
            int vk = code(p);
            if (!_stricmp(p, "Aucune") || !_stricmp(p, "None")) { of[action].clear(); return; }
            const bool before = action == precedent || action == piece_avant;
            if (!_stricmp(p, "auto") && (before || action == suivant || action == piece_apres)) {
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
            char v[128];
            GetPrivateProfileStringA("Touches", kDefaults[i].key, kDefaults[i].value, v, sizeof v, ini);
            set(i, v, layout);
            GetPrivateProfileStringA("Manette", kDefaults[i].key, kPad[i], v, sizeof v, ini);
            set_pad(i, v);
        }
        mouse = option(ini, "Touches", "Souris", true);
        const auto cut = [&](int a) { of[a].clear(); pad[a].clear(); }; // une fonction coupee n'a plus de touche, donc plus rien a l'ecran
        if (!option(ini, "Options", "Prereglages", true)) cut(preset1), cut(preset2), cut(preset3);
        if (!option(ini, "Options", "DernierePiece", true)) cut(derniere);
    }
    std::string first(int action) const { return of[action].empty() ? "" : shown(of[action][0]); }
};
} // namespace touches
