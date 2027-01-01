#pragma once
#include "categories.hpp"
#include "taille.hpp"

namespace qmw {
// Dissimulation et les rappels du coffre gardent leur valeur pendant toute la session : ne jamais abandonner une
// carte cachee en cours de partie. Le reste peut changer depuis la page de Kerosene (changerOptions).
struct Options {
    bool dissimulation, raccourcis, oeil, rappel, anticipation, stabiliser;
    bool uneSeule, vetement, armesCourtes;
    Categories categories{};
    bool limiteTaille = false;
    uint8_t vetementsAjoutes = 1; // rangement::Ajoutes : 0 declares, 1 vestes et manteaux, 2 tous
    taille::Reglages mesure{};
    template<class Lire> static Options charger(Lire lire, bool liste) {
        const bool active = lire("General","Concealment");
        const bool rappel = active && lire("Trunk","RecallAtTrunk");
        return {active, active && lire("Display","ButtonHint"),
                active && lire("Display","ConcealmentEyes"),
                rappel, rappel && lire("Trunk","EarlyRecall"), lire("Advanced","LimitWheelTo60FPS"),
                active && lire("Rules","OneGunOnly"), active && lire("Rules","OuterwearRequired"),
                active && liste};
    }
    static Options depuisIni(const char* ini) {
        const auto lire=[ini](const char* section,const char* cle){ return settings::flag(ini,section,cle); };
        // [Rules] GunLimit : la taille, la liste courte, ou rien. Une valeur inconnue vaut la taille.
        const std::string limite=settings::text(ini,"Rules","GunLimit");
        const bool liste=!_stricmp(limite.c_str(),"list");
        Options result = charger(lire,liste);
        if(result.armesCourtes)result.categories=Categories::charger(ini);
        result.limiteTaille=result.dissimulation&&!liste&&_stricmp(limite.c_str(),"none");
        const std::string ajoutes=settings::text(ini,"Rules","AddedClothes");
        result.vetementsAjoutes=!_stricmp(ajoutes.c_str(),"listed")?0:!_stricmp(ajoutes.c_str(),"all")?2:1;
        auto& m=result.mesure;
        m.equite=lire("SizeLimit","SameSizesForBoth");
        m.vestesCourtes=lire("SizeLimit","ShortJackets");
        m.crosseRentree=lire("SizeLimit","FoldStocks");
        m.souple=lire("SizeLimit","Forgiving");
        const auto nombre=[ini](const char* cle,float haut){return settings::number(ini,"SizeLimit",cle,0,haut);};
        const auto mm=[&](const char* cle){return int(nombre(cle,50)*10+.5f);};
        m.longueurOuvert=mm("ExtraLengthOpen");
        m.longueurFerme=mm("ExtraLengthClosed");
        m.largeur=mm("ExtraHeight");
        m.soupleMm=mm("ForgivingExtra");
        m.soupleOuvert=nombre("ForgivingOpenPercent",100);
        m.soupleFerme=nombre("ForgivingClosedPercent",100);
        return result;
    }
};
}
