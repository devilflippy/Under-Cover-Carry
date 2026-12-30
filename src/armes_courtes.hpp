#pragma once
// Option « armes courtes seulement ». Tables fixes, aucune mesure, aucun appel par image.
// Identifiants des armes de GTA VI 1.0.2.1 : weapon_catalog.hpp de VISE.
#include "tenue_joueur.hpp"

namespace rangement {
// Armes admises, et celles que la 1.0.2 laissait deja au jeu. Trie pour la recherche dichotomique.
inline constexpr uint32_t armesCourtes[] = {
    0x01B42DD9u, // Kozlov Hind, seul fusil d'assaut
    0x218CBD7Du, // Girardi Verro
    0x241C85A2u, // Wortham W-10
    0x29EB8AE0u, // Fairview Kalinga .50
    0x362C337Eu, // Girardi ES9
    0x3B209582u, // Deever Tech DSG
    0x40C2BFB8u, // Wortham WCR1
    0x42A2194Au, // Schlamm DW-9
    0x5875B5DCu, // Klose K17
    0x58A6DAA2u, // Klose K17 MCD
    0x5EA6E528u, // BZI Vatra
    0x63701876u, // Duke 1922
    0x63900E61u, // Duke Mustang .357
    0x73C0E6BDu, // Fortune & Son Gorse 425
    0x78F78BADu, // AdB PD-90
    0x7F0243FEu, // Pistolet de l'histoire
    0x817F229Bu, // Zhang Wu Type 9
    0x9B877501u, // Vom Feuer VF5, sauf Guardia Brothers
    0x9FCAD864u, // Schlamm DRX
    0xA0F6D6A7u, // Scorpio Nipper .38
    0xA96D4140u, // Scorpio Akulus
    0xB0942FB7u, // Hawk & Little .38
    0xB46F4EFEu, // Girardi ES18
    0xDD26FA33u, // Mason & Keen Shortstraw
    0xEDDA1BF8u, // Vom Feuer VF5C
    0xF6A49C8Cu, // Shrewsbury Hobo
};
// Armes du jeu refusees. Une declaration du joueur ne les change pas.
inline constexpr uint32_t armesLongues[] = {
    0x13A8DC79u, // Fortune & Son Laird 350
    0x1CDD313Eu, // Hillinger Heathen
    0x1FEF3CBDu, // Hauners H-AT RPG
    0x298D4E30u, // Duke 556
    0x2E40179Cu, // Girardi AZ1200
    0x2F824957u, // Fairview FF-SR
    0x3A7F4DE1u, // Shrewsbury Drifter
    0x3DB03763u, // Shrewsbury SM-69
    0x5694B416u, // Wortham W-22
    0x5DD5E66Du, // Kozlov KZ-59
    0x5DDF8E20u, // Hauners H-AT, histoire
    0x62315124u, // Kozlov KVGA-12
    0x6EE185ACu, // Mason & Keen Longshot
    0x7115D13Au, // Deever Tech GLR40
    0x77080F3Eu, // Wortham W-14
    0x8A47693Cu, // Goodwin Comshot 12
    0x9A605B86u, // Hillinger Boomer
    0x9C7767FEu, // Arras Bullhead
    0xA13BCF8Eu, // Fusil d'assaut de l'histoire
    0xA4C51AAEu, // Girardi Super400
    0xACBF3E81u, // Hillinger M306
    0xB371B958u, // Vom Feuer VF-G1
    0xC4E9D4EDu, // Shrewsbury SMS-01
    0xCF339C0Du, // Hillinger M306 TMR
    0xD1882243u, // AdB M350 Combat MG
    0xD20C3144u, // AdB FRA
    0xE33BF980u, // Fusil a pompe de l'histoire
    0xE685E32Fu, // Hawk & Little Mediator
    0xF238661Cu, // Fortune & Son Moreland 850
    0xF2FB85F4u, // Goodwin LMG 6
    0xF6F083A9u, // Fairview FF-50
};
static_assert(std::is_sorted(std::begin(armesCourtes),std::end(armesCourtes)));
static_assert(std::is_sorted(std::begin(armesLongues),std::end(armesLongues)));

// La seule arme dont une version unique change le verdict.
constexpr uint32_t vf5=0x9B877501u,corpsVf5=0xA67D2C84u,guardiaBrothers=0x6856D78Eu;

// Categories du jeu, joaat de GROUP_*. Relevees par VISE.
enum Groupe : uint32_t { pistolet=0x18D5FA97u,revolver=0xBE5B8969u,mitraillette=0xC6E9A5C5u,fusil=0x39D5C192u,
                         pompe=0x33431399u,precision=0xB7BBD827u,lanceur=0x992827F7u };

// [Weapons.Addons] : les canons scies de mods, que le jeu range avec tous les fusils a pompe.
struct ArmesAjoutees {
 std::vector<uint32_t> scies;
 void ajouter(std::string_view ligne){
  std::string valeur;
  if(const auto hash=declaration(ligne,valeur);hash&&valeur=="sawnoff")scies.push_back(hash);
 }
 void trier(){std::sort(scies.begin(),scies.end());}
 void charger(const char* ini){
  scies.clear();
  lireSection(ini,"Weapons.Addons",[&](const char* s){ajouter(s);});
  trier();
 }
 bool scie(uint32_t arme)const{return std::binary_search(scies.begin(),scies.end(),arme);}
};
// corps, groupe et uneMain interrogent le jeu : appeles seulement quand la table ne suffit pas.
template<class Corps,class LireGroupe,class UneMain>
Refus armeCourte(uint32_t arme,const ArmesAjoutees& ajouts,Corps corps,LireGroupe groupe,UneMain uneMain){
 if(arme==vf5){
  const uint32_t c=corps();
  return !c?Refus::armeInconnue:c==guardiaBrothers?Refus::arme:Refus::aucun;
 }
 if(std::binary_search(std::begin(armesCourtes),std::end(armesCourtes),arme))return Refus::aucun;
 if(std::binary_search(std::begin(armesLongues),std::end(armesLongues),arme))return Refus::arme;
 switch(groupe()){
  case 0:return Refus::armeInconnue;
  case mitraillette:case pistolet:case revolver:return Refus::aucun; // les deux derniers restent au jeu
  case pompe:return ajouts.scie(arme)?Refus::aucun:Refus::arme;
  case fusil:case precision:case lanceur:return Refus::arme;
  default:return uneMain()?Refus::aucun:Refus::arme;
 }
}
}
