// Le vrai code de lecture_garde_robe.hpp, face a un inventaire simule. Compte chaque appel au jeu.
#include <windows.h>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include "armes_courtes.hpp"
#include "options_roue.hpp"
#include "montage.hpp"
namespace {
using montage::Guid;
using montage::Ped;
using montage::Record;
using montage::invoke_native;
using montage::native_true;
struct Longue { int place{}; uint32_t arme{}; Guid id{}; bool cachee=false; rangement::Refus refus{}; };
Longue longues[8]{};
int inventaire=1,appels=0;
alignas(16) Ped p{1,2};
qmw::Options optionsRoue{};
bool joueurValide(){return false;} // la tenue reste illisible ici : seule l'arme est jugee
bool native(uint64_t id,const uint64_t* args,int n,uint64_t out[2]){return montage::g_call(id,args,n,out);}
void say(const char*,...){}
#include "lecture_garde_robe.hpp"

struct Piece { uint32_t slot,item; bool montee; };
std::vector<Piece> pieces;
uint32_t armeSimulee=0,groupeSimule=0;
bool uneMainSimulee=false;
void ecrire(Record& r,uint32_t item,uint32_t slot,bool montee,uint32_t enfants){
 r=Record{};
 r.b[0]=9;memcpy(r.b+0x10,&item,4);memcpy(r.b+0x24,&slot,4);r.b[0x28]=montee;memcpy(r.b+0x38,&enfants,4);
}
bool jeu(uint64_t id,const uint64_t* a,int,uint64_t* out){
 ++appels;
 out[0]=0;
 if(id==montage::kItem){ecrire(*(Record*)a[2],armeSimulee,0,true,(uint32_t)pieces.size());out[0]=1;}
 else if(id==montage::kChild){
  if(a[2]<pieces.size()){const auto& c=pieces[a[2]];ecrire(*(Record*)a[3],c.item,c.slot,c.montee,0);out[0]=1;}
 }else if(id==0xAE6600DA1235EB35ULL)out[0]=groupeSimule;
 else if(id==0x478505F826AA011BULL)out[0]=uneMainSimulee;
 else assert(false);
 return true;
}
Record arme(uint32_t item){armeSimulee=item;Record r;ecrire(r,item,0,true,(uint32_t)pieces.size());return r;}
template<class F> int compter(F f){appels=0;f();return appels;}
}
int main(){
 using rangement::Refus;
 montage::g_call=jeu;
 optionsRoue.armesCourtes=true;
 pieces={{1,11,true},{2,22,true},{rangement::corpsVf5,0x7CBC35A1,false},{rangement::corpsVf5,0x9DA186B7,true},{3,33,true}};
 // Arme de la table : aucun appel, meme a l'ouverture.
 for(uint32_t code:{0x78F78BADu,0x298D4E30u,0xF6A49C8Cu,0x62315124u}){
  const auto r=arme(code);
  Refus v{};
  assert(!compter([&]{v=verdictArme(6,r);})&&v==(code==0x78F78BAD||code==0xF6A49C8C?Refus::aucun:Refus::arme));
 }
 // VF5 : le corps est lu une fois, puis un seul appel par releve.
 auto r=arme(rangement::vf5);
 const int ouverture=compter([&]{assert(verdictArme(4,r)==Refus::aucun);});
 const int releve=compter([&]{assert(verdictArme(4,r)==Refus::aucun);});
 assert(ouverture==4&&releve==1);
 pieces[3].montee=false;pieces.push_back({rangement::corpsVf5,rangement::guardiaBrothers,true}); // change roue ouverte
 r=arme(rangement::vf5);
 assert(verdictArme(4,r)==Refus::arme);
 Longue l;l.arme=rangement::vf5;l.id=r.guid();l.refus=Refus::aucun; // verdict perime
 assert(limite(l)==Refus::arme);
 // Une arme cachee, devenue refusee, se reprend toujours, et sans appel.
 l.cachee=true;l.refus=Refus::arme;
 optionsRoue.uneSeule=optionsRoue.vetement=true;longues[4]=l;
 assert(!compter([&]{assert(limite(l)==Refus::aucun);}));
 l.arme=0x298D4E30;assert(limite(l)==Refus::aucun);
 longues[4]={};
 // Corps illisible : refuse, mais relu au releve suivant.
 pieces.clear();r=arme(rangement::vf5);
 assert(verdictArme(4,r)==Refus::armeInconnue);
 pieces={{rangement::corpsVf5,0x7CBC35A1,true}};r=arme(rangement::vf5);
 assert(verdictArme(4,r)==Refus::aucun);
 // Arme de mod : la categorie est lue une fois.
 r=arme(0x2234ABCD);
 for(auto [groupe,uneMain,attendu,cout]:{std::tuple{0xC6E9A5C5u,false,Refus::aucun,1},std::tuple{0x39D5C192u,true,Refus::arme,1},
                                         std::tuple{0x11u,true,Refus::aucun,2},std::tuple{0u,true,Refus::armeInconnue,1}}){
  groupeSimule=groupe;uneMainSimulee=uneMain;
  for(auto& v:verdicts)v={};
  assert(compter([&]{assert(verdictArme(2,r)==attendu);})==cout);
  assert(!compter([&]{assert(verdictArme(2,r)==attendu);}));
 }
 // Option coupee : limite ne regarde que les regles de la 1.0.2.
 optionsRoue.armesCourtes=false;
 l={};l.arme=0x298D4E30;l.refus=Refus::arme;
 optionsRoue.uneSeule=true;optionsRoue.vetement=false;
 assert(!compter([&]{assert(limite(l)==Refus::aucun);}));
 longues[6].cachee=true;assert(limite(l)==Refus::deja);
 longues[6]={};optionsRoue.vetement=true;assert(limite(l)==Refus::inconnue);
 // 9 interrupteurs indépendants, appliqués uniquement en mode court.
 optionsRoue={};
 assert(qmw::Categories::charger("tests\\reglages-1.0.2.ini").ajouts==0);
 assert(qmw::Categories::charger("mods\\UnderCoverCarry\\UnderCoverCarry.default.ini").ajouts==0);
 const auto custom=qmw::Options::depuisIni("tests\\categories.ini");
 assert(custom.armesCourtes && custom.categories.ajouts==((1u<<unsigned(qmw::Classe::Mitraillettes))|(1u<<unsigned(qmw::Classe::Lanceurs))));
 static_assert(qmw::classeModele(0x5DDF8E20)==qmw::Classe::Lanceurs);
 static_assert(qmw::classeModele(0xA13BCF8E)==qmw::Classe::FusilsAssaut);
 static_assert(qmw::classeModele(0x7F0243FE)==qmw::Classe::HorsFiltre);
 static_assert(qmw::classeModele(0x63701876)==qmw::Classe::HorsFiltre);
 static_assert(qmw::classeModele(0xA96D4140)==qmw::Classe::HorsFiltre);
 static_assert(unsigned(qmw::Classe::Nombre)==9);
 static_assert(qmw::classeModele(0xE33BF980)==qmw::Classe::FusilsAPompe);
 const uint32_t cas[]={rangement::vf5,0x62315124,0x298D4E30,
                       0xE685E32F,0xF6F083A9,0xD1882243,0x5DDF8E20,0x9C7767FE,0x2234ABCD};
 static_assert(std::size(cas)==unsigned(qmw::Classe::Nombre));
 groupeSimule=0x11u;uneMainSimulee=false;
 optionsRoue.armesCourtes=true;
 for(unsigned mask=0;mask<(1u<<std::size(cas));++mask){
  optionsRoue.categories.ajouts=mask;
  assert(!optionsRoue.categories.ajoute(qmw::Classe::HorsFiltre));
  for(unsigned j=0;j<std::size(cas);++j){
   const auto verdict=jugerArme(cas[j],rangement::guardiaBrothers);
   assert(verdict==((mask&(1u<<j))?Refus::aucun:Refus::arme));
   Longue x{};x.arme=cas[j];x.refus=verdict;
   if(x.arme!=rangement::vf5)assert(limite(x)==verdict);
   x.cachee=true;assert(limite(x)==Refus::aucun);
  }
  for(auto id:{0x01B42DD9u,0x78F78BADu,0xF6A49C8Cu})assert(jugerArme(id,0)==Refus::aucun);
 }
 optionsRoue=custom;
 optionsRoue.vetement=false;
 groupeSimule=rangement::pompe;
 assert(compter([&]{assert(jugerArme(0x2234ABCD,0)==Refus::arme);})==1);
 assert(jugerArme(0x5DDF8E20,0)==Refus::aucun);
 assert(jugerArme(0x298D4E30,0)==Refus::arme);
 assert(!compter([&]{assert(verdictArme(4,arme(rangement::vf5))==Refus::aucun);}));
 optionsRoue.categories.ajouts=1u<<unsigned(qmw::Classe::FusilsAssaut);
 assert(jugerArme(0x298D4E30,0)==Refus::aucun);
 assert(jugerArme(0xE685E32F,0)==Refus::arme);
 assert(jugerArme(rangement::vf5,rangement::guardiaBrothers)==Refus::arme);
 optionsRoue.armesCourtes=false;
 assert(jugerArme(0xE685E32F,0)==Refus::aucun);
 puts("Categories: 512 masks x 9 classes, INI, short list, story, mods and retrieval OK");
 printf("Verdicts : OK. Appels au jeu : table 0, VF5 %d a l'ouverture puis %d par releve, arme de mod 1 ou 2\n",ouverture,releve);
}
