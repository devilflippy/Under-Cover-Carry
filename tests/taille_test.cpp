// La regle de taille seule, contre les mesures sur photos. Aucun jeu, aucune fenetre : se compile partout.
#undef NDEBUG
#include "taille.hpp"
#include <cassert>
#include <chrono>
#include <cstdio>
#include <initializer_list>
using namespace taille;
namespace {
struct Tenue { Coupe coupe; bool lucia; };
// Les treize vetements etalons ; les deux combinaisons de Jason partagent le meme gabarit.
constexpr Tenue tenues[]={{ouvertCourt,false},{ouvertMoyen,false},{ouvertLong,false},{fermeMoyen,false},{combinaison,false},{combinaison,false},
 {ouvertCourt,true},{ouvertMoyen,true},{ouvertLong,true},{fermeCourt,true},{fermeMoyen,true},{fermeLong,true},{combinaison,true}};
Reglages usine;
int compter(Taille t){int n=0;for(auto [c,l]:tenues)n+=tient(t,gabarit(c,l,usine),fermee(c),usine);return n;}
uint32_t emplacementDe(const Modele& m,uint32_t code){
 if(!code)return 0;
 for(int k=0;k<m.nombre;++k)if(Montage::chercher(emplacements[m.debut+k],code))return emplacements[m.debut+k].code;
 return m.corps;
}
Montage monter(uint32_t arme,std::initializer_list<uint32_t> codes){
 Lu lues[10];int n=0;
 for(auto c:codes)lues[n++]={emplacementDe(*modele(arme),c),c};
 Montage m;assert(m.lire(arme,lues,n)&&!m.inconnue);
 return m;
}
bool pres(int mm,double cm){return mm>=cm*10-6&&mm<=cm*10+6;}
constexpr uint32_t duke=0x298D4E30,vatra=0x5EA6E528,dw9=0x42A2194A,vf5=0x9B877501,vf5c=0xEDDA1BF8,kz=0x5DD5E66D,kvga=0x62315124,
 fra=0xD20C3144,vfg1=0xB371B958,hat=0x1FEF3CBD,hind=0x01B42DD9;
}
int main(){
 setvbuf(stdout,nullptr,_IONBF,0);
 static_assert(std::size(coupes)==255);
 for(size_t i=1;i<std::size(modeles);++i)assert(modeles[i-1].arme<modeles[i].arme);
 // Essai 1, tailles mesurees, crosse dessinee : les dix resultats du banc.
 const int attendus[]={10,0,5,2,3,5,5,5,8,0};int k=0;
 for(Taille t:{Taille{451,331},{650,229},{558,287},{606,287},{586,291},{576,291},{521,217},{575,217},{486,217},{856,255}})assert(compter(t)==attendus[k++]);
 // Crosse rentree, montages mesures dans les essais 1 et 2.
 struct Cas { const char* nom; uint32_t arme; std::initializer_list<uint32_t> pieces; double ouverte,rentree; int tenues; };
 for(const Cas& c:std::initializer_list<Cas>{
  {"Vatra Light",vatra,{0x63D01389},65,45.7,10},{"DW-9 Heavy",dw9,{0x61691D5A},55.8,40,13},{"DW-9 Light",dw9,{0x7DE6435A},60.6,40,13},
  {"VF5C Light",vf5c,{0xBB150CD0},57.6,32,13},{"VF5 Light",vf5,{0xBB150CD0},70.2,44.7,10},
  {"VF5 Standard",vf5,{},68.7,53.7,5},{"VF5C Standard",vf5c,{0xB1907884},56.2,41.2,13},{"Midlife Crisis",vf5,{0xE0FB4976},68.7,53.7,5},
  {"Duke 7 pouces",duke,{0x0D9EE64F,0x58E0FEDB,0x9BA8A4F5},57.5,53.4,5},{"Duke 7 pouces sans crosse",duke,{0x0D9EE64F,0x58E0FEDB,0x9BA8A4F5,0x5242F7D1},52.1,52.1,5},
  {"KZ-59 10 pouces Light",kz,{0x0671660D,0x327F35E0},74.4,51.4,8},{"KZ-59 12 pouces Light",kz,{0x993F8BAB,0x327F35E0},79.4,56.4,5},
  {"KVGA-12 court",kvga,{0x7F5C15BE},80,54.6,5},{"FRA court Light",fra,{0xCE2CC1FE,0x7B031D14},87.2,61.2,2},
  {"VF-G1",vfg1,{},80,60.9,2},{"VF-G1 7 pouces Light",vfg1,{0xCBD9D028,0x604F6643},76.5,52.5,5},{"H-AT",hat,{},65.9,65.9,3},
  {"Kolt sans lunette",duke,{0x60DAF863},59.1,59.1,2},{"Nightmare",kz,{0x619A96E0},74,55.7,5},{"Pete's",kz,{0x2C65966E},82,58.5,3},
  {"Raul's CQB",duke,{0x2D4B3165},66.6,66.6,0},{"Guardia Brothers FRA",fra,{0xE2D331AF},95.8,69.8,0},{"Star Spangled",duke,{0x5F754AA1},86.9,82.8,0},
  {"Duke d'origine",duke,{0x9BA8A4F5},85.8,81.7,0},{"Double Cross",vatra,{0xC40F3EC4},39.5,39.5,13},{"Crabshack",vf5,{0x9DA186B7},44.7,44.7,10},
  {"Guardia Brothers VF5",vf5,{0x6856D78E},75,75,0},{"Hind",hind,{},43.2,43.2,10}}){
  const auto m=monter(c.arme,c.pieces);const auto a=m.mesurer(false),b=m.mesurer(true);
  const int n=compter(b);
  printf("%-26s %5.1f %5.1f x %4.1f  %2d tenues\n",c.nom,a.longueur/10.,b.longueur/10.,b.hauteur/10.,n);
  if(!(pres(a.longueur,c.ouverte)&&pres(b.longueur,c.rentree)&&n==c.tenues)){printf("  ATTENDU %.1f %.1f %d\n",c.ouverte,c.rentree,c.tenues);k=-1;}
 }
 assert(k>0);
 // Meme code de crosse (Standard Polymer), deux armes : fixe sur la KZ-59 classique, rabattable sur celle de Pete, reconnue a son corps.
 constexpr uint32_t pete=0x2C65966E,polymer=0xD92E72FA;
 const auto classique=monter(kz,{polymer}),memes=monter(kz,{0x993F8BAB,0x224DCFF9,polymer});
 assert(classique.mesurer(true).longueur==classique.mesurer(false).longueur&&memes.mesurer(true).longueur==memes.mesurer(false).longueur);
 for(const auto& m:{monter(kz,{pete}),monter(kz,{pete,polymer}),monter(kz,{pete,0x993F8BAB,0x224DCFF9,polymer})})
  assert(m.mesurer(false).longueur-m.mesurer(true).longueur==235&&pres(m.mesurer(true).longueur,58.5)&&compter(m.mesurer(true))==3);
 printf("KZ-59 Standard Polymer     %5.1f, meme canon que Pete %5.1f  %d et %d tenues\n",classique.mesurer(true).longueur/10.,memes.mesurer(true).longueur/10.,compter(classique.mesurer(true)),compter(memes.mesurer(true)));
 // Une piece montee sur une unique ne se voit pas : elle ne compte pas, et rien n'aide.
 {
  const auto nue=monter(vf5c,{0xE2E00556}),chargee=monter(vf5c,{0xE2E00556,0xEE1562E6,0xA093831E});
  assert(nue.fixe&&nue.mesurer(true).longueur==chargee.mesurer(true).longueur&&nue.mesurer(true).hauteur==chargee.mesurer(true).hauteur);
  const auto court=juger(nue,gabarit(ouvertCourt,false,usine),false,usine),moyen=juger(nue,gabarit(ouvertMoyen,false,usine),false,usine);
  printf("Scrapper %d x %d mm, veste courte %d, moyenne %d\n",nue.mesurer(true).longueur,nue.mesurer(true).hauteur,oeil(court),oeil(moyen));
  assert(oeil(court)==croix&&oeilPiece(nue,court,0xB77890EE,true)==sans);
 }
 // Chaque unique est reconnue par son corps, sur son modele, et par lui seul.
 for(const auto& u:uniques){
  int vues=0;for(const auto& v:uniques)vues+=v.corps==u.corps;
  const auto* m=modele(u.arme);assert(vues==1&&m);
  const Lu l{m->corps,u.corps};Montage a;assert(a.lire(u.arme,&l,1)&&a.ecartLongueur==u.longueur&&a.ecartHauteur==u.hauteur);
 }
}
