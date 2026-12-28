#pragma once
#include "touches.hpp"

namespace qmw {
// Les deux modules gardent les memes options pendant toute la session.
// En particulier, ne jamais abandonner une carte cachee en cours de partie.
struct Options {
    bool dissimulation, raccourcis, oeil, rappel, anticipation, stabiliser;
    bool uneSeule, vetement;
    template<class Lire> static Options charger(Lire lire) {
        const bool active = lire("Dissimulation");
        const bool rappel = active && lire("RappelCoffre");
        return {active, active && lire("RaccourcisDissimulation"),
                active && lire("OeilBarre"),
                rappel, rappel && lire("RappelAnticipeCoffre"), lire("AntiClignotement"),
                active && lire("UneSeuleArme"), active && lire("VetementRequis")};
    }
    static Options depuisIni(const char* ini) {
        return charger([ini](const char* cle){ return touches::option(ini,"Options",cle,true); });
    }
};
}
