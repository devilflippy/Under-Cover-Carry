#pragma once
#include "categories.hpp"
#include "taille.hpp"

namespace qmw {
// Les deux modules gardent les memes options pendant toute la session.
// En particulier, ne jamais abandonner une carte cachee en cours de partie.
struct Options {
    bool dissimulation, raccourcis, oeil, rappel, anticipation, stabiliser;
    bool uneSeule, vetement, armesCourtes;
    Categories categories{};
    bool limiteTaille = false;
    taille::Reglages mesure{};
    static constexpr const char* kTaille = "Options.Concealment.Size";
    // Une valeur illisible ou hors bornes laisse le reglage d'origine. La virgule vaut un point.
    static float nombre(const char* ini, const char* cle, float usuel, float haut) {
        char t[24]{};
        GetPrivateProfileStringA(kTaille, cle, "", t, sizeof t, ini);
        for (char& c : t) if (c == ',') c = '.';
        char* fin = t; const float v = strtof(t, &fin);
        while (*fin == ' ' || *fin == '\t') ++fin;
        return fin == t || (*fin && *fin != ';') || !(v >= 0 && v <= haut) ? usuel : v;
    }
    template<class Lire> static Options charger(Lire lire) {
        const bool active = lire("Dissimulation");
        const bool rappel = active && lire("RappelCoffre");
        return {active, active && lire("RaccourcisDissimulation"),
                active && lire("OeilBarre"),
                rappel, rappel && lire("RappelAnticipeCoffre"), lire("LimiteRoue60"),
                active && lire("UneSeuleArme"), active && lire("VetementRequis"),
                active && lire("ArmesCourtes")};
    }
    static Options depuisIni(const char* ini) {
        // Tout est actif par defaut, sauf l'option armes courtes et la limite a 60 images par seconde.
        Options result = charger([ini](const char* cle){ return touches::option(ini,"Options",cle,strcmp(cle,"ArmesCourtes")&&strcmp(cle,"LimiteRoue60")); });
        if(result.armesCourtes)result.categories=Categories::charger(ini);
        // La liste courte remplace la mesure : jamais les deux a la fois.
        result.limiteTaille=result.dissimulation&&!result.armesCourtes&&touches::option(ini,kTaille,"LimiteTaille",true);
        auto& m=result.mesure;
        m.equite=touches::option(ini,kTaille,"Equite",true);
        m.vestesCourtes=touches::option(ini,kTaille,"VestesCourtes",true);
        m.crosseRentree=touches::option(ini,kTaille,"CrosseRentree",true);
        m.souple=touches::option(ini,kTaille,"Souple",false);
        const auto mm=[ini](const char* cle,float cm){return int(nombre(ini,cle,cm,50)*10+.5f);};
        m.longueurOuvert=mm("MargeLongueurOuvert",3);
        m.longueurFerme=mm("MargeLongueurFerme",4);
        m.largeur=mm("MargeLargeur",3);
        m.soupleMm=mm("SoupleCm",2);
        m.soupleOuvert=nombre(ini,"SoupleOuvertPourcent",10,100);
        m.soupleFerme=nombre(ini,"SoupleFermePourcent",15,100);
        return result;
    }
};
}
