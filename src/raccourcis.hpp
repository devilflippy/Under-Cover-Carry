#pragma once
#include "dessin.hpp"
#include "page.hpp"

namespace rangement {
// Positions de la roue en hauteurs d'écran.
inline constexpr float positions[8][2] = {{0,-.2517f},{.2142f,-.1502f},{.2702f,0},{.2142f,.1502f},
                                         {0,.2517f},{-.2142f,.1502f},{-.2702f,0},{-.2142f,-.1502f}};
enum class Etat { vide, portee, reserve };
struct Case {
    int place;
    Etat etat;
    bool visible, vide, imageCorrecte, active;
};
inline bool afficher(const Case& c, const touches::Keys& keys) {
    if (c.place < 0 || c.place >= 8 || c.etat == Etat::vide ||
        !c.visible || c.vide || !c.imageCorrecte || (!c.active && c.etat != Etat::reserve)) return false;
    const auto& gauche = keys.now(touches::piece_avant);
    const auto& droite = keys.now(touches::piece_apres);
    constexpr float bord = .1752f / 2 + .0036f + .0128f;
    const auto& [x,y] = positions[c.place];
    if (!gauche.empty()) dessin::key(gauche.front(), x - bord, y);
    if (!droite.empty()) dessin::key(droite.front(), x + bord, y, true);
    return !gauche.empty() || !droite.empty();
}
}
