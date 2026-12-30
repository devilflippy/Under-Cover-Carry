#pragma once
#include "touches.hpp"
#include <cstdint>

namespace qmw {
enum class Classe : unsigned { Mitraillettes, FusilsAPompe, FusilsAssaut, Fusils, FusilsPrecision, Mitrailleuses, Lanceurs, ArmesSpeciales, Autres, Nombre, HorsFiltre };
struct Categories {
    unsigned ajouts = 0;
    static constexpr const char* noms[] = {
        "Mitraillettes", "FusilsAPompe", "FusilsAssaut", "Fusils", "FusilsPrecision", "Mitrailleuses", "Lanceurs", "ArmesSpeciales", "Autres"
    };
    static_assert(sizeof(noms)/sizeof(noms[0]) == unsigned(Classe::Nombre));
    static Categories charger(const char* ini) {
        Categories resultat;
        for(unsigned i=0; i<unsigned(Classe::Nombre); ++i)
            if(touches::option(ini,"Weapons.Categories",noms[i],false))
                resultat.ajouts |= 1u << i;
        return resultat;
    }
    bool ajoute(Classe c) const {return c < Classe::Nombre && (ajouts & (1u << unsigned(c))) != 0;}
};
// HorsFiltre : armes de poing natives, sans option INI, jamais incluses dans Autres.
// Catalogue 1.0.2.1, y compris les quatre variantes histoire. Aucun appel au jeu.
constexpr Classe classeModele(uint32_t arme) {
 switch(arme) {
  case 0x01B42DD9u: return Classe::FusilsAssaut; // Kozlov Hind
  case 0x13A8DC79u: return Classe::FusilsPrecision; // Fortune & Son Laird 350
  case 0x1CDD313Eu: return Classe::FusilsAssaut; // Hillinger Heathen
  case 0x1FEF3CBDu: return Classe::Lanceurs; // Hauners H-AT
  case 0x218CBD7Du: return Classe::FusilsAPompe; // Girardi Verro
  case 0x241C85A2u: return Classe::Mitraillettes; // Wortham W-10
  case 0x298D4E30u: return Classe::FusilsAssaut; // Duke 556
  case 0x29EB8AE0u: return Classe::HorsFiltre; // Fairview Kalinga .50
  case 0x2E40179Cu: return Classe::FusilsAPompe; // Girardi AZ1200
  case 0x2F824957u: return Classe::FusilsPrecision; // Fairview FF-SR
  case 0x362C337Eu: return Classe::HorsFiltre; // Girardi ES9
  case 0x3A7F4DE1u: return Classe::FusilsAPompe; // Shrewsbury Drifter
  case 0x3B209582u: return Classe::Mitraillettes; // Deever Tech DSG
  case 0x3DB03763u: return Classe::FusilsPrecision; // Shrewsbury SM-69
  case 0x40C2BFB8u: return Classe::HorsFiltre; // Wortham WCR1
  case 0x42A2194Au: return Classe::Mitraillettes; // Schlamm DW-9
  case 0x5694B416u: return Classe::Fusils; // Wortham W-22
  case 0x5875B5DCu: return Classe::HorsFiltre; // Klose K17
  case 0x58A6DAA2u: return Classe::HorsFiltre; // Klose K17 MCD
  case 0x5DD5E66Du: return Classe::FusilsAssaut; // Kozlov KZ-59
  case 0x5DDF8E20u: return Classe::Lanceurs; // Hauners H-AT (Story Version)
  case 0x5EA6E528u: return Classe::Mitraillettes; // BZI Vatra
  case 0x62315124u: return Classe::FusilsAPompe; // Kozlov KVGA-12
  case 0x63701876u: return Classe::HorsFiltre; // Duke 1922
  case 0x63900E61u: return Classe::HorsFiltre; // Duke Mustang .357
  case 0x6EE185ACu: return Classe::FusilsAPompe; // Mason & Keen Longshot
  case 0x7115D13Au: return Classe::Lanceurs; // Deever Tech GLR40
  case 0x73C0E6BDu: return Classe::FusilsAPompe; // Fortune & Son Gorse 425
  case 0x77080F3Eu: return Classe::Fusils; // Wortham W-14
  case 0x78F78BADu: return Classe::Mitraillettes; // AdB PD-90
  case 0x796A1F2Au: return Classe::HorsFiltre; // Hawk & Little Morgan
  case 0x7F0243FEu: return Classe::HorsFiltre; // Pistol (Story Version)
  case 0x817F229Bu: return Classe::Mitraillettes; // Zhang Wu Type 9
  case 0x8A47693Cu: return Classe::FusilsAPompe; // Goodwin Comshot 12
  case 0x9A605B86u: return Classe::Lanceurs; // Hillinger Boomer
  case 0x9B877501u: return Classe::Mitraillettes; // Vom Feuer VF5
  case 0x9C7767FEu: return Classe::ArmesSpeciales; // Arras Bullhead
  case 0x9FCAD864u: return Classe::HorsFiltre; // Schlamm DRX
  case 0xA0F6D6A7u: return Classe::HorsFiltre; // Scorpio Nipper .38
  case 0xA13BCF8Eu: return Classe::FusilsAssaut; // Assault Rifle (Story Version)
  case 0xA4C51AAEu: return Classe::FusilsAPompe; // Girardi Super400
  case 0xA96D4140u: return Classe::HorsFiltre; // Scorpio Akulus
  case 0xACBF3E81u: return Classe::Fusils; // Hillinger M306
  case 0xB0942FB7u: return Classe::HorsFiltre; // Hawk & Little .38
  case 0xB371B958u: return Classe::FusilsAssaut; // Vom Feuer VF-G1
  case 0xB46F4EFEu: return Classe::HorsFiltre; // Girardi ES18
  case 0xC4E9D4EDu: return Classe::FusilsPrecision; // Shrewsbury SMS-01
  case 0xCECD88ABu: return Classe::ArmesSpeciales; // Arras Flasher
  case 0xCF339C0Du: return Classe::Fusils; // Hillinger M306 TMR
  case 0xD1882243u: return Classe::Mitrailleuses; // AdB M350
  case 0xD20C3144u: return Classe::FusilsAssaut; // AdB FRA
  case 0xDD26FA33u: return Classe::FusilsAPompe; // Mason & Keen Shortstraw
  case 0xE33BF980u: return Classe::FusilsAPompe; // Shotgun (Story Version)
  case 0xE685E32Fu: return Classe::Fusils; // Hawk & Little Mediator
  case 0xEDDA1BF8u: return Classe::Mitraillettes; // Vom Feuer VF5C
  case 0xF238661Cu: return Classe::FusilsAPompe; // Fortune & Son Moreland 850
  case 0xF2FB85F4u: return Classe::Mitrailleuses; // Goodwin LMG 6
  case 0xF591E1D5u: return Classe::ArmesSpeciales; // Coil Shocker
  case 0xF6A49C8Cu: return Classe::FusilsAPompe; // Shrewsbury Hobo
  case 0xF6F083A9u: return Classe::FusilsPrecision; // Fairview FF-50
  default: return Classe::Autres;
 }
}
}
