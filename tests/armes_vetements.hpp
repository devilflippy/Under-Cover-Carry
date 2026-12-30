// Verdicts de l'option armes courtes, puis table des vetements, hors du jeu.
namespace {
using namespace rangement;
struct Appels { int corps=0,groupe=0,main=0; int total()const{return corps+groupe+main;} };
Refus juger(uint32_t arme,uint32_t corps,uint32_t groupe,bool uneMain,const ArmesAjoutees& ajouts,Appels* appels=nullptr){
 Appels a;
 const auto r=armeCourte(arme,ajouts,[&]{++a.corps;return corps;},[&]{++a.groupe;return groupe;},[&]{++a.main;return uneMain;});
 if(appels)*appels=a;
 return r;
}
int armesCourtesTest(){
 int n=0;
 const ArmesAjoutees vide;
 Appels a;
 // Corps d'origine puis uniques du plan, releves par le Photo Studio.
 struct Modele { uint32_t arme; bool courte; std::vector<uint32_t> corps; };
 const Modele modeles[]={
  {0x78F78BAD,true,{0xBD4CC99D}},                                              // PD-90
  {0x5EA6E528,true,{0xE3124708,0x7AC01354,0x2734929A,0x0A9F3C6B,0xC40F3EC4}},  // Vatra
  {0x42A2194A,true,{0x22B49BD0,0x53371ED1,0x879291FC}},                        // DW-9
  {0x9B877501,true,{0x7CBC35A1,0x9DA186B7,0xE0FB4976}},                        // VF5
  {0xEDDA1BF8,true,{0x7D2C4648,0xE2E00556}},                                   // VF5C
  {0xF6A49C8C,true,{0xD9140C1B,0x8BE3AA44,0xD7979F08}},                        // Hobo
  {0xDD26FA33,true,{0x6264C1DF,0xE6E3A4E2}},                                   // Shortstraw
  {0x73C0E6BD,true,{0x33A00291,0x6DBBEA37,0x1EAC0CE3,0xF1652289}},             // Gorse 425
  {0x218CBD7D,true,{0x14D0F57D,0x92AC39DC}},                                   // Verro
  {0x01B42DD9,true,{0x7B0B69C1,0xDAE3171D}},                                   // Hind
  {0xF238661C,false,{0x5E3316E5,0xFC3C459D,0xA9D4522F,0xA0BB0FA6}},            // Moreland 850
  {0x62315124,false,{0xE0A915AD,0x79E5735B}},                                  // KVGA-12
  {0x2E40179C,false,{0xAFC4AB95,0xFE7650AC}},                                  // AZ1200
  {0xA4C51AAE,false,{0x4BCA61CF,0x4024A027,0x0D6F81AE}},                       // Super400
  {0x8A47693C,false,{0xD4CA8A71,0xEC552A26,0xA634A68B}},                       // Comshot 12
  {0x6EE185AC,false,{0x20E33E89,0xD93F5080}},                                  // Longshot
  {0x3A7F4DE1,false,{0xE05085EC,0x80CDCB78,0x11A1B24A}},                       // Drifter
 };
 for(const auto& m:modeles)for(const auto corps:m.corps){
  // Le groupe et la prise simules disent le contraire : la table seule decide.
  assert(juger(m.arme,corps,m.courte?fusil:mitraillette,!m.courte,vide,&a)==(m.courte?Refus::aucun:Refus::arme));
  assert(a.total()==(m.arme==vf5));++n;
 }
 assert(juger(vf5,guardiaBrothers,mitraillette,true,vide)==Refus::arme);++n;
 assert(juger(vf5,0,mitraillette,true,vide)==Refus::armeInconnue);++n; // corps illisible
 ArmesAjoutees triche;
 for(const auto arme:armesLongues)triche.scies.push_back(arme);
 triche.trier();
 for(const auto arme:armesLongues){assert(juger(arme,0,pompe,true,triche)==Refus::arme);++n;}
 // Flasher et Coil Shocker, dans la place des pistolets : hors de la liste, laisses au jeu. Groupes releves le 30/12/2026.
 for(const auto arme:{0xCECD88ABu,0xF591E1D5u})assert(!std::binary_search(std::begin(armesCourtes),std::end(armesCourtes),arme));
 assert(juger(0xCECD88ABu,0,pistolet,true,vide)==Refus::aucun&&juger(0xF591E1D5u,0,0x29268262u,true,vide)==Refus::aucun);++n;
 for(const auto arme:{0x3B209582u,0x241C85A2u,0x817F229Bu,0x7F0243FEu}){
  assert(juger(arme,0,0,false,vide,&a)==Refus::aucun&&!a.total());++n;
 }
 // Armes de mods.
 ArmesAjoutees ajouts;
 ajouts.ajouter(" 0x2234ABCD = SawnOff ");ajouts.ajouter("2234ABC0=shotgun");ajouts.ajouter("0x2234ABC1");ajouts.trier();
 assert(ajouts.scies.size()==1);++n;
 struct Mod { uint32_t arme,groupe; bool uneMain; Refus attendu; };
 for(const auto& m:{Mod{0x2234ABCD,pompe,false,Refus::aucun},Mod{0x2234ABC0,pompe,false,Refus::arme},
                    Mod{0x2234ABC0,pompe,true,Refus::arme},Mod{0x2234ABCD,fusil,false,Refus::arme},
                    Mod{0x2234ABC2,mitraillette,false,Refus::aucun},Mod{0x2234ABC2,fusil,true,Refus::arme},
                    Mod{0x2234ABC2,precision,true,Refus::arme},Mod{0x2234ABC2,lanceur,true,Refus::arme},
                    Mod{0x2234ABC2,pistolet,true,Refus::aucun},Mod{0x2234ABC2,revolver,true,Refus::aucun},
                    Mod{0x2234ABC2,0x12345678,true,Refus::aucun},Mod{0x2234ABC2,0x12345678,false,Refus::arme},
                    Mod{0x2234ABCD,0,true,Refus::armeInconnue}}){
  assert(juger(m.arme,0,m.groupe,m.uneMain,ajouts,&a)==m.attendu&&a.total()<=2&&!a.corps);++n;
 }
 // Temps d'un verdict, armes de la table puis arme de mod, sans le cout des appels au jeu.
 volatile int somme=0;
 constexpr int tours=200000;
 const auto debut=std::chrono::steady_clock::now();
 for(int t=0;t<tours;++t)for(const auto& m:modeles)somme=somme+int(juger(m.arme+(t&1?0u:1u),0x7CBC35A1,mitraillette,true,vide));
 const double ns=std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-debut).count()/tours/std::size(modeles);
 printf("Armes : %d controles OK, tables %zu octets, verdict %.1f ns\n",n,sizeof armesCourtes+sizeof armesLongues,ns);
 return n;
}
int vetementsTest(){
 // Chaque vetement photographie garde le verdict de Julien. Les autres couleurs suivent, voir le generateur.
 FILE* f=fopen("../tools/vetements-tries.csv","r");
 assert(f);
 Catalogue table;
 char ligne[512];
 int oui=0,non=0;
 fgets(ligne,sizeof ligne,f);
 while(fgets(ligne,sizeof ligne,f)){
  uint32_t code=0;
  assert(sscanf(ligne,"%x;",&code)==1);
  const bool accepte=strstr(ligne,";accept")!=nullptr,refuse=strstr(ligne,";refus")!=nullptr;
  assert(accepte!=refuse&&table.accepte(code)==accepte);
  ++(accepte?oui:non);
 }
 fclose(f);
 assert(oui==122&&non==14&&std::size(vetements)==255);
 printf("Vetements : %d valides, %d refuses, table %zu octets\n",oui,non,sizeof vetements);
 return oui+non;
}
}
