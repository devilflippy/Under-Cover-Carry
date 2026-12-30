#pragma once
#include "categories.hpp"

namespace qmw {
// Les deux modules gardent les memes options pendant toute la session.
// En particulier, ne jamais abandonner une carte cachee en cours de partie.
struct Options {
    bool dissimulation, raccourcis, oeil, rappel, anticipation, stabiliser;
    bool uneSeule, vetement, armesCourtes;
    Categories categories{};
    template<class Lire> static Options charger(Lire lire) {
        const bool active = lire("Dissimulation");
        const bool rappel = active && lire("RappelCoffre");
        return {active, active && lire("RaccourcisDissimulation"),
                active && lire("OeilBarre"),
                rappel, rappel && lire("RappelAnticipeCoffre"), lire("AntiClignotement"),
                active && lire("UneSeuleArme"), active && lire("VetementRequis"),
                active && lire("ArmesCourtes")};
    }
    static Options depuisIni(const char* ini) {
        // Tout est actif par defaut, sauf l'option armes courtes.
        Options result = charger([ini](const char* cle){ return touches::option(ini,"Options",cle,strcmp(cle,"ArmesCourtes")!=0); });
        if(result.armesCourtes)result.categories=Categories::charger(ini);
        return result;
    }
};
}
