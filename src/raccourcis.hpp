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
// Dans la case, sur la bande des munitions : l'oeil a gauche, la touche a droite, les chiffres au milieu.
inline constexpr float bande = .0408f, coinOeil = -.0695f, coinTouche = .0820f;
// La roue du jeu met environ 130 ms a apparaitre, et la case choisie est connue un peu avant d'etre redessinee.
// Un appui compte seulement s'il commence sur la roue normale. Quick Mount Wheel lit la meme
// croix vers le bas dans Personnaliser : un appui tenu d'une page a l'autre reste a la premiere.
struct Appui {
 bool normale=false,tenu=false;
 bool suivre(bool roueNormale,bool presse){
  const bool compte=roueNormale&&normale&&presse&&!tenu;
  normale=roueNormale;tenu=presse;
  return compte;
 }
};
struct Apparition {
    static constexpr uint64_t attente = 130, fondu = 80;
    static constexpr int tours = 2;
    uint64_t ouverte = 0, choisie = 0, vue = 0;
    int focus = -1, reste = 0;
    static float monter(uint64_t depuis) { return depuis >= fondu ? 1.f : (float)depuis / fondu; }
    void fermer() { ouverte = 0; focus = -1; }
    float roue(uint64_t now) { // une fois par tour
        if (now - vue > 100) fermer(); // retour de Personnaliser, des objets ou du coffre
        vue = now;
        if (!ouverte) ouverte = now;
        return now - ouverte < attente ? 0.f : monter(now - ouverte - attente);
    }
    float touche(int f, uint64_t now) { // une fois par tour, apres roue()
        if (f != focus) {
            reste = focus < 0 ? 0 : tours; // a l'ouverture, roue() attend deja
            focus = f; choisie = now;
        }
        if (reste > 0) { --reste; choisie = now; return 0; }
        return choisie == ouverte ? 1.f : monter(now - choisie);
    }
};
inline bool afficher(const Case& c, const touches::Keys& keys) {
    if (c.place < 0 || c.place >= 8 || c.etat == Etat::vide ||
        !c.visible || c.vide || !c.imageCorrecte || (!c.active && c.etat != Etat::reserve)) return false;
    const auto& touche = keys.now(touches::dissimuler);
    if (touche.empty()) return false;
    const auto& [x,y] = positions[c.place];
    dessin::small_key(touche.front(), x + coinTouche, y + bande);
    return true;
}
}
