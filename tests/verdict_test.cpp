// Le vrai code de lecture_garde_robe.hpp, face a un inventaire simule. Compte chaque appel au jeu.
#include <windows.h>
#include <chrono>
#include <initializer_list>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include "armes_courtes.hpp"
#include "options_roue.hpp"
#include "montage.hpp"
#include "dessin.hpp"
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
bool joueurPresent=false;
bool joueurValide(){return joueurPresent;} // la tenue reste illisible ici : seule l'arme est jugee, la taille recoit sa tenue a la main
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
// Une garde-robe simulee : le corps de Jason, des pieces rangees, puis ce qui est porte.
int categoriesLues=0,piecesRangees=0;
std::vector<uint32_t> portes;
uint32_t categorieSimulee=0;
bool garderobe(uint64_t id,const uint64_t* a,int,uint64_t* out){
 out[0]=0;
 if(id==0x6DEF2C9A2589560CULL)out[0]=0xB7431D4F0C0A634FULL;
 else if(id==0xE7A37576779202C1ULL){((uint64_t*)a[4])[0]=9;out[0]=1;}
 else if(id==montage::kItem){ecrire(*(Record*)a[2],0x350BCC77,0,true,uint32_t(1+piecesRangees+portes.size()));out[0]=1;}
 else if(id==montage::kChild){
  const auto n=(size_t)a[2],debut=size_t(1+piecesRangees);auto& r=*(Record*)a[3];
  if(!n)ecrire(r,rangement::corpsJason,0,false,0);
  else if(n<debut)ecrire(r,0x70000000u+(uint32_t)n,0,false,0);
  else ecrire(r,portes[n-debut],0,true,0);
  out[0]=1;
 }else if(id==0xDD880D8F2B9452E2ULL){++categoriesLues;out[0]=categorieSimulee;}
 else assert(false);
 return true;
}
void vetementsAjoutes(){
 using rangement::Ajoutes;
 using rangement::Tenue;
 const auto avant=montage::g_call;
 montage::g_call=garderobe;joueurPresent=true;
 constexpr uint32_t veste=0x2234ABC0,refusee=0x2468B0C7; // un vetement de mod ; 777 Hoodie, refuse au tri
 struct Cas { uint32_t categorie; Ajoutes regle; taille::Coupe coupe; };
 for(const auto& c:{Cas{0xB82D0DBA,Ajoutes::vestes,taille::ouvertMoyen},Cas{0xE06D30CE,Ajoutes::vestes,taille::ouvertLong},
                    Cas{0x70D4BE6A,Ajoutes::vestes,taille::aucune},Cas{0x70D4BE6A,Ajoutes::tous,taille::fermeMoyen},
                    Cas{0xAC641C9A,Ajoutes::tous,taille::ouvertMoyen},Cas{0x1B3E549C,Ajoutes::tous,taille::aucune},
                    Cas{0,Ajoutes::tous,taille::aucune},Cas{0xB82D0DBA,Ajoutes::declares,taille::aucune}}){
  gardeRobe={};gardeRobe.regle=c.regle;categorieSimulee=c.categorie;portes={veste};categoriesLues=0;
  for(int i=0;i<2;++i)assert(tenueActuelle()==(c.coupe?Tenue::valide:Tenue::inadequate)); // la seconde fois sans rien demander
  assert(categoriesLues==(c.regle!=Ajoutes::declares)&&gardeRobe.coupe(veste)==c.coupe);
 }
 // Un vetement du jeu refuse au tri le reste, et la liste du joueur passe avant la categorie.
 gardeRobe={};gardeRobe.regle=Ajoutes::tous;categorieSimulee=0xB82D0DBA;categoriesLues=0;portes={refusee};
 assert(tenueActuelle()==Tenue::inadequate&&!categoriesLues);
 gardeRobe.ajouter("0x2234ABC0 = none");gardeRobe.trier();portes={veste};
 assert(tenueActuelle()==Tenue::inadequate&&!categoriesLues);
 // Une garde-robe remplie par Leonida Outfitters.
 gardeRobe={};gardeRobe.regle=Ajoutes::vestes;piecesRangees=25000;
 assert(tenueActuelle()==Tenue::valide&&categoriesLues==1&&vetementPorte==veste);
 gardeRobe={};piecesRangees=0;montage::g_call=avant;joueurPresent=false;
}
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
 vetementsAjoutes();
 assert(qmw::Options::depuisIni("mods\\UnderCoverCarry\\UnderCoverCarry.default.ini").vetementsAjoutes==1);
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
 // ---- limite de taille : verdict, raison et oeil de chaque piece.
 {
  optionsRoue=qmw::Options::depuisIni("mods\\UnderCoverCarry\\UnderCoverCarry.default.ini");
  const auto& o=optionsRoue;
  assert(o.limiteTaille&&!o.armesCourtes&&o.mesure.equite&&o.mesure.vestesCourtes&&o.mesure.crosseRentree&&!o.mesure.souple&&
         o.mesure.longueurOuvert==30&&o.mesure.longueurFerme==40&&o.mesure.largeur==30&&o.mesure.soupleMm==20);
  assert(!custom.limiteTaille); // la liste courte remplace la mesure
  const auto porter=[](taille::Coupe c){tenueLue={true,rangement::Tenue::valide,c,false};};
  constexpr uint32_t duke=0x298D4E30,vf5c=0xEDDA1BF8;
  constexpr uint32_t canon=0xD63DF56E,bouche=0x9D37D1A6,crosse=0xA6768E58,lunette=0xA801CF6D,chargeur=0xDFC84584;
  const auto monter=[](uint32_t arme,std::initializer_list<taille::Lu> l){Pieces r;for(auto x:l)r.noter(*taille::modele(arme),x.emplacement,x.piece);return r;};
  const auto dire=[&](uint32_t arme,const Pieces& x,taille::Oeil oeil,const char* attendu){
   const auto j=jugerTaille(arme,x);const auto s=raisonTaille(j);
   if(j.oeil!=oeil||s!=attendu){printf("%d %s\n",j.oeil,s.c_str());assert(false);}
  };
  porter(taille::ouvertLong);
  auto court=monter(duke,{{canon,0x0D9EE64F},{bouche,0x9BA8A4F5},{chargeur,0x2B2BF784},{0x908FD4AE,0x8D265C55}});
  assert(court.n==3);                                                    // la lampe est ignoree
  dire(duke,court,taille::vert,"");
  auto x=court;x.poser(canon,0x276D19EB);dire(duke,x,taille::rouge,"Too long: Barrel 16.5\" Standard");
  x=court;x.poser(bouche,0xDCC9B6E9);dire(duke,x,taille::rouge,"Too long: Deever Tech Suppressor");
  x.poser(canon,0x276D19EB);dire(duke,x,taille::rouge,"Too long: Barrel 16.5\" Standard + Deever Tech Suppressor");
  x=court;x.poser(canon,0x3BF0C2F2);dire(duke,x,taille::rouge,"Too long: Barrel 10.5\" Short");
  x=court;x.poser(lunette,0xC46E2FAE);dire(duke,x,taille::rouge,"Scope not allowed: Flexor 2\xC3\x97 Fixed Zoom");
  x.poser(canon,0x276D19EB);dire(duke,x,taille::rouge,"Scope not allowed: Flexor 2\xC3\x97 Fixed Zoom. Too long: Barrel 16.5\" Standard");
  x=court;x.poser(canon,0x12345678);dire(duke,x,taille::rouge,"One part has no known size");
  porter(taille::ouvertCourt);dire(duke,court,taille::croix,"Too long for this outfit, whatever the parts");
  // Une ou l'autre : VF5C, bouche longue sans nom et crosse d'origine, sous une veste longue.
  porter(taille::ouvertLong);
  x=monter(vf5c,{{0xB77890EE,0x935A2D71},{0x8BC7F872,0xB1907884}});
  dire(vf5c,x,taille::rouge,"Too long: Muzzle device or Stock Standard, even collapsed, change just one");
  // VF5 d'origine : 53,7 cm crosse rentree, 68,7 ouverte. Une veste ouverte longue la cache, une moyenne non.
  dire(rangement::vf5,{},taille::vert,"");
  porter(taille::ouvertMoyen);dire(rangement::vf5,{},taille::rouge,"Too long: Stock Standard, even collapsed");
  optionsRoue.mesure.crosseRentree=false;porter(taille::ouvertLong);dire(rangement::vf5,{},taille::rouge,"Too long: Stock Standard");
  optionsRoue.mesure.crosseRentree=true;
  optionsRoue.mesure.vestesCourtes=false;porter(taille::ouvertCourt);dire(vf5c,{},taille::croix,"This jacket is too short");optionsRoue.mesure.vestesCourtes=true;
  dire(0xE685E32F,{},taille::croix,"This weapon type cannot be hidden");
  dire(0x5DDF8E20,{},taille::croix,"This weapon type cannot be hidden"); // H-AT de l'histoire
  tenueLue={true,rangement::Tenue::inadequate};dire(vf5c,{},taille::croix,"Jacket, coat or hoodie required");
  tenueLue={true,rangement::Tenue::inconnue};dire(vf5c,{},taille::croix,"Outfit not recognized");
  optionsRoue.vetement=false;dire(duke,monter(duke,{}),taille::vert,"");optionsRoue.vetement=true;
  // Exceptions : le refus l'emporte, et « toujours » garde la tenue et l'interdiction des lunettes.
  porter(taille::ouvertCourt);
  exceptions.ajouter("0x298D4E30 = always");dire(duke,court,taille::vert,"");
  x=court;x.poser(lunette,0xC46E2FAE);dire(duke,x,taille::rouge,"Scope not allowed: Flexor 2\xC3\x97 Fixed Zoom");
  exceptions.ajouter("0x298D4E30 = never");std::sort(exceptions.armes.begin(),exceptions.armes.end());
  dire(duke,court,taille::croix,"Refused in your settings");exceptions.armes.clear();
  // L'oeil d'une piece : rouge si elle empeche, rien si une autre bloque deja, vert si l'arme passe avec elle.
  porter(taille::ouvertLong);
  const auto piece=[&](Pieces y,uint32_t e,uint32_t q){
   if(e!=0x908FD4AE)y.poser(e,q);
   const auto j=jugerTaille(duke,y);
   return j.refus==Refus::aucun?taille::vert:taille::oeilPiece(j.montage,j.verdict,e,true);
  };
  assert(piece(court,crosse,0x5242F7D1)==taille::vert&&piece(court,bouche,0xDCC9B6E9)==taille::rouge&&piece(court,0x908FD4AE,1)==taille::vert);
  x=court;x.poser(canon,0x276D19EB);
  assert(piece(x,0x908FD4AE,1)==taille::sans&&piece(x,chargeur,0x58E0FEDB)==taille::sans&&piece(x,bouche,0xDCC9B6E9)==taille::rouge);
  assert(piece(x,canon,0x0D9EE64F)==taille::vert);
  const auto t0=std::chrono::steady_clock::now();
  int n=0;for(int i=0;i<200000;++i)n+=jugerTaille(duke,x).oeil;
  printf("Taille : raisons et yeux OK. Un jugement : %.2f microseconde (%d)\n",
         std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t0).count()/200000,n>0);
  optionsRoue=custom;
 }
 puts("Categories: 512 masks x 9 classes, INI, short list, story, mods and retrieval OK");
 printf("Verdicts : OK. Appels au jeu : table 0, VF5 %d a l'ouverture puis %d par releve, arme de mod 1 ou 2\n",ouverture,releve);
}
