// Le mod entier face a un faux jeu : six places d'armes, inventaire, roue. Aucun jeu lance.
#undef NDEBUG
#include "../src/carry.cpp"
#include <cassert>
#include <fstream>
#include <map>
namespace {
constexpr uint32_t duke=0x298D4E30,mediator=0xE685E32F,pistolet=0x362C337E,achetees=0x7A78C04D;
constexpr Guid liste{9,9};
struct Arme { uint32_t code; Guid id; bool achetee; int place; bool reserve; }; // place -1 : pas sur le corps
std::vector<Arme> monde;
uint32_t main_=0;
uint8_t* jeu; // image du jeu
alignas(16) uint8_t entite[0x100],equipement[0x20],porteur[0x200],tenues[6][0x30];
bool panne=false; int deplacements=0,ajouts=0,natifs=0;
uint64_t horloge=1000,joueur=1;int sonInventaire=1;
void poser(uint64_t ou,const void* v,size_t n){memcpy((void*)ou,v,n);}
void retour(uint32_t rva,void* v){uint8_t c[12]={0x48,0xB8};memcpy(c+2,&v,8);c[10]=0xFF;c[11]=0xE0;memcpy(jeu+rva,c,12);}
uint64_t rendEntite(const Ped*){if(panne)RaiseException(EXCEPTION_ACCESS_VIOLATION,0,0,nullptr);return (uint64_t)entite;}
uint64_t rendEquipement(uint32_t){return (uint64_t)equipement;}
Arme* par(Guid g){for(auto& a:monde)if(a.id==g)return &a;return nullptr;}
void ranger(){ // recopie le monde dans la memoire lue par on_body
 memset(porteur,0,sizeof porteur);
 for(int k=0;k<6;++k){ // des donnees sans arme a la suite de chaque place, comme dans le jeu
  const uint64_t dechet=0x150504D5;poser((uint64_t)porteur+0x88+0x28*k+16,&dechet,8);
 }
 for(auto& a:monde){
  const int k=main_==a.code&&a.place>=0?0:a.place;
  if(k<0)continue;
  const Guid t{montage::turned(a.id.a),montage::turned(a.id.b)};
  memcpy(tenues[k],&t,16);memcpy(tenues[k]+0x28,&a.code,4);
  const uint64_t q=(uint64_t)tenues[k];
  for(int j:{0,8})poser((uint64_t)porteur+0x88+0x28*k+j,&q,8);
 }
}
uint64_t arguments[16],resultat[2];int nombre;uint64_t natifEnCours;
int libre(){for(int k:{4,5})if(std::none_of(monde.begin(),monde.end(),[&](auto& a){return a.place==k;}))return k;return -1;}
void fiche(Record& r,const Arme& a){
 r=Record{};memcpy(r.b,&a.id,16);memcpy(r.b+0x10,&a.code,4);
 const uint32_t s=a.achetee?achetees:0x1D2757A5;memcpy(r.b+0x24,&s,4);
}
uint64_t* appeler(){
 const auto* a=arguments;++natifs;resultat[0]=resultat[1]=0;
 const auto guid=[&](int i){Guid g;memcpy(&g,(void*)a[i],16);return g;};
 switch(natifEnCours){
 case kPlayerPed:resultat[0]=joueur;resultat[1]=joueur?2:0;break;
 case montage::kInventory:resultat[0]=sonInventaire;break;
 case montage::kHeld:resultat[0]=main_;break;
 case montage::kTake:main_=(uint32_t)a[2]==montage::kBareHands?0:(uint32_t)a[2];ranger();break;
 case montage::kItem:
  if(guid(1)==liste){auto& r=*(Record*)a[2];r=Record{};const uint32_t n=(uint32_t)monde.size();memcpy(r.b,&liste,16);memcpy(r.b+0x38,&n,4);resultat[0]=1;}
  else if(auto x=par(guid(1))){fiche(*(Record*)a[2],*x);resultat[0]=1;}
  break;
 case montage::kChild:if(guid(1)==liste&&a[2]<monde.size()){fiche(*(Record*)a[3],monde[a[2]]);resultat[0]=1;}break;
 case 0xFDC7DDEE3681F2DCULL:resultat[0]=par(guid(1))!=nullptr;break;
 case 0x1CBF7518D855D957ULL:memcpy((void*)a[2],&liste,16);resultat[0]=1;break;
 case 0xE7A37576779202C1ULL:
  for(auto& x:monde)if(x.code==a[2]&&((uint32_t)a[3]==achetees?x.achetee:(uint32_t)a[3]==0xB0D77466&&x.reserve)){memcpy((void*)a[4],&x.id,16);resultat[0]=1;break;}
  break;
 case 0xDCA728E5A6798C28ULL:resultat[0]=a[0]==duke||a[0]==mediator;break;
 case has:for(auto& x:monde)if(x.code==a[2]&&x.place>=0)resultat[0]=1;break;
 case 0xD682BA28A7788719ULL:resultat[0]=1;break;
 case removeToLocker:{auto x=par(guid(1));assert(x&&x->place>=0&&main_!=x->code);x->place=-1;++deplacements;ranger();break;}
 case restoreItem:{auto x=par(guid(1));assert(x&&x->place<0);x->place=libre();assert(x->place>=0);x->reserve=false;++deplacements;ranger();break;}
 case 0x7736AFC7CCE82124ULL:break;
 case page::kObject:case page::kNotify:break;
 default:printf("natif inattendu %016llX\n",natifEnCours);assert(false);
 }
 return resultat;
}
// La roue : cartes locales, images rangees dans la table du jeu.
page::View vue;uint8_t racine[0x200];page::Card cartes[8];
struct Ligne{uint32_t code,vide=0;uint64_t avant[3]{};uint64_t rangs=0;uint16_t n=1;uint8_t reste[6]{};};
static_assert(sizeof(Ligne)==0x30);
Ligne table[3];uint64_t images[3][3];uint8_t catalogue[0x200];
uint64_t image(uint32_t c){return c==duke?0xD1:c==mediator?0xD2:0xD3;}
void carte(int i,uint32_t code){
 cartes[i]={};
 const uint64_t pic=code?image(code):0;memcpy(cartes[i].b+page::kPicture,&pic,8);
 cartes[i].b[page::kVisible]=1;cartes[i].b[page::kEmpty]=!code;cartes[i].b[page::kEnabled]=code!=0;
}
void choisir(int f){memcpy(racine+page::kFocus,&f,4);}
std::string textes;int formes=0;float gauche,droite,haut,bas;uint32_t opaque=0;
bool touche(int f,bool appui=false){ // un tour de roue bien etabli : rend vrai si la touche C est dessinee
 choisir(f);
 relever(vue);
 apparition={};apparition.ouverte=apparition.choisie=1;apparition.focus=f;apparition.vue=GetTickCount64();
 textes.clear();afficherManuel(vue,appui);
 return textes.find('B')==0;
}
Guid A{0x80000000,0x43ACAB91},B{0x80000000,0xCE49EE61},P{0x80000000,0xAF32A1B9},A2{0x80000000,0x11111111};
void depart(int placeDuke,int placeMediator,uint32_t enMain){
 monde={{duke,A,true,placeDuke,false},{mediator,B,true,placeMediator,false},{pistolet,P,true,2,false}};
 main_=enMain;ranger();
 for(auto& l:longues)l={};
 attente=nullptr;deplacements=0;
 for(int i=0;i<8;++i)carte(i,0);
 carte(0,pistolet);carte(4,duke);carte(6,mediator);
}
void intact(){ // rien de perdu, rien de double
 assert(monde.size()==3&&!ajouts&&par(A)&&par(B)&&par(P));
}
}
// ---- image de controle : les polygones et les textes tels que le mod les demande
std::ofstream dessins;
int planche(const char* fichier){
 dessins.open(fichier);
 dessin::g_poly=poly=[](const float* xy,int n,uint32_t c){dessins<<"P "<<std::hex<<c<<std::dec;for(int i=0;i<2*n;++i)dessins<<' '<<xy[i];dessins<<'\n';};
 dessin::g_text=[](const char* s,float x,float y,float t,uint32_t c,int al,int){dessins<<"T "<<std::hex<<c<<std::dec<<' '<<x<<' '<<y<<' '<<t<<' '<<al<<' '<<s<<'\n';};
 dessin::g_width=[](const char* s,float t,int){return strlen(s)*t*.42f/dessin::g_ratio;};
 for(float ratio:{16.f/9,64.f/27})for(int mode=0;mode<3;++mode){
  dessin::g_ratio=ratio;keys.on_pad=mode>0;dessin::g_playstation=mode==1;
  dessins<<"IMAGE "<<ratio<<' '<<mode<<'\n';
  for(int i=0;i<8;++i){
   const auto [x,y]=rangement::positions[i];
   dessins<<"CASE "<<dessin::sx(x)<<' '<<dessin::sy(y)<<' '<<.1752f/ratio<<' '<<.118f<<'\n';
   rangement::afficher({i,rangement::Etat::portee,true,false,true,true},keys);
   badge(i,mode==1?Marque::croix:mode==2?Marque::vert:Marque::cachee);
  }
 }
 return 0;
}
int main(int argc,char** argv){
 jeu=(uint8_t*)VirtualAlloc(nullptr,0xB000000,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE);
 assert(jeu);
 montage::g_base=page::g_base=(uint64_t)jeu;
 retour(0x0526E340,(void*)&rendEntite);retour(0x050E1520,(void*)&rendEquipement);
 const uint32_t poignee=7;memcpy(entite+0x9C,&poignee,4);
 const uint64_t q=(uint64_t)porteur;memcpy(equipement+0x10,&q,8);
 g_init=[](uint64_t id){natifEnCours=id;nombre=0;};g_push=[](uint64_t v){arguments[nombre++]=v;};g_call=appeler;
 g_wait=[](DWORD){};montage::g_call=native;
 uint32_t codes[]={duke,pistolet,mediator};std::sort(codes,codes+3);
 for(int i=0;i<3;++i){images[i][0]=image(codes[i]);table[i].code=codes[i];table[i].rangs=(uint64_t)images[i];}
 uint64_t v=(uint64_t)table;memcpy(catalogue+0x110,&v,8);const uint16_t n=3;memcpy(catalogue+0x118,&n,2);
 v=(uint64_t)catalogue;poser((uint64_t)jeu+0xABB75A0,&v,8);
 vue.root=(uint64_t)racine;for(int i=0;i<8;++i)vue.card[i]=(uint64_t)&cartes[i];
 keys.set(touches::dissimuler,"B",nullptr);keys.set_pad(touches::dissimuler,"DpadDown");
 assert(keys.pad[touches::dissimuler]==std::vector<int>{manette::Down});
 if(argc==2)return planche(argv[1]);
 poly=dessin::g_poly=[](const float*,int,uint32_t c){++formes;opaque=c&0xFF;};
 dessin::g_text=[](const char* s,float,float,float,uint32_t,int,int){textes+=s;};
 dessin::g_width=[](const char*,float,int){return .009f;};
 p=me();inventaire=montage::inventory(p);
 optionsRoue={true,true,true,true,true,false,true,false,false};
 int controles=0;
 // Chaque arme longue, a chaque place d'epaule, mains nues ou l'autre en main.
 for(auto [d,m]:{std::pair{5,4},std::pair{4,5}})for(uint32_t enMain:{0u,duke,mediator}){
  for(int f:{4,6}){
   const uint32_t code=f==4?duke:mediator;const Guid id=f==4?A:B;
   depart(d,m,enMain);
   assert(touche(4)&&touche(6)&&!touche(0)&&!touche(2));       // invite sur les deux, pas ailleurs
   assert(longues[f].arme==code&&longues[f].id==id);
   touche(f,true);assert(attente==&longues[f]);                // un appui
   touche(f,true);assert(!attente);                            // le second annule
   touche(f,true);assert(attente);
   attente=nullptr;assert(transfert(longues[f])&&longues[f].cachee&&deplacements==1&&par(id)->place<0);
   intact();carte(f,0);assert(touche(f)&&longues[f].cachee);   // reprise proposee, l'arme fantome reste
   // Changement de tenue : la reprise n'est jamais bloquee, meme avec la regle des vetements.
   optionsRoue.vetement=true;assert(limite(longues[f])==rangement::Refus::aucun);optionsRoue.vetement=false;
   main_=0;ranger();nettoyer();for(auto& l:longues)l.adresse=l.racine=0;
   assert(transfert(longues[f])&&!longues[f].cachee&&deplacements==2&&par(id)->place>=4);
   assert(main_==0);                                          // vue sur l'epaule : plus besoin de la prendre en main
   intact();controles+=12;
  }
 }
 // Coffre : reprise automatique de l'exemplaire exact dans la sixieme place, puis carte rendue au jeu.
 depart(5,4,0);touche(4);assert(transfert(longues[4]));
 sortieCoffre=1;finirCoffre();assert(par(A)->place==5&&deplacements==2);
 sortieCoffre=1;finirCoffre();assert(!longues[4].cachee&&!longues[4].arme&&deplacements==2);intact();
 carte(4,duke);assert(touche(4));
 // Partie rechargee : nouveau joueur, puis nouvel inventaire. Le mod les suit, et l'arme cachee de l'autre revient avec lui.
 for(auto [j,inv]:{std::pair{5,1},std::pair{1,9},std::pair{5,9}}){
  depart(5,4,0);touche(4);assert(transfert(longues[4])&&longues[4].cachee);
  joueur=j;sonInventaire=inv;assert(!joueurValide());
  suivreJoueur();assert(joueurValide()&&!longues[4].cachee&&!attente);
  carte(4,0);carte(6,mediator);assert(touche(6)&&longues[6].id==B);
  joueur=0;suivreJoueur();assert(p.a==(uint64_t)j);          // personne : rien ne change
  joueur=1;sonInventaire=1;suivreJoueur();assert(joueurValide()&&longues[4].cachee&&longues[4].id==A);
  sortieCoffre=1;finirCoffre();assert(par(A)->place>=4);intact();controles+=6;
 }
 depart(5,4,0);
 joueur=7;suivreJoueur();assert(joueurValide()&&touche(4)&&touche(6));joueur=1;suivreJoueur();assert(joueurValide()&&touche(4));
 // Depot volontaire au coffre : respecte.
 assert(transfert(longues[4]));par(A)->reserve=true;sortieCoffre=1;finirCoffre();
 assert(!longues[4].cachee&&par(A)->place<0&&deplacements==3);controles+=6;
 // Un exemplaire ramasse, non achete, dans la sixieme place : toujours refuse.
 depart(-1,4,0);monde.push_back({duke,A2,false,5,false});ranger();
 assert(!touche(4)&&!longues[4].arme);
 // Deux exemplaires differents sur le corps : aucun choix au hasard.
 monde[0].place=3;ranger();assert(!touche(4)&&!longues[4].arme);controles+=2;
 // Cout d'un releve, et lecture protegee.
 depart(5,4,0);std::vector<Record> body;natifs=0;montage::on_body(p,body);
 const int cout=natifs;assert(body.size()==3&&cout==4);
 // Fondu : rien avant 130 ms, puis montee, rien pendant deux tours apres un changement de case.
 rangement::Apparition a;
 assert(a.roue(1000)==0&&a.touche(4,1000)==1&&a.roue(1090)==0&&a.roue(1129)==0);
 assert(a.roue(1170)==.5f&&a.touche(4,1170)==1&&a.roue(1210)==1);
 a.roue(1220);assert(a.touche(6,1220)==0);a.roue(1236);assert(a.touche(6,1236)==0);
 a.roue(1252);assert(a.touche(6,1252)>0&&a.touche(6,1252)<1);a.roue(1340);assert(a.touche(6,1340)==1);
 assert(a.roue(1500)==0&&a.roue(1600)==0&&a.roue(1640)>0); // roue quittee puis revenue
 // Croix bas partagee avec Quick Mount Wheel : jamais un appui commence dans Personnaliser, ni tenu d'une page a l'autre.
 rangement::Appui b;
 assert(!b.suivre(true,false)&&b.suivre(true,true)&&!b.suivre(true,true));                    // un appui, une fois
 assert(!b.suivre(false,true)&&!b.suivre(true,true));                                          // tenu : aller et retour
 assert(!b.suivre(false,false)&&!b.suivre(false,true)&&!b.suivre(true,true)&&!b.suivre(true,false)&&b.suivre(true,true));
 b={};assert(!b.suivre(false,false)&&!b.suivre(true,true)&&!b.suivre(true,true));              // enfoncee au moment ou la page change
 controles+=4;
 // La couche reste vivante, invisible, seulement s'il y a une arme longue.
 touche(4);formes=0;garderCouche();assert(formes==1&&opaque==1);
 for(auto& l:longues)l={};formes=0;garderCouche();assert(!formes);controles+=14;
 panne=true;montage::on_body(p,body);assert(body.empty()&&montage::g_fault);++controles;
 printf("Inventaire : %d controles OK. Releve : %d appels au jeu pour trois armes portees\n",controles,cout);
}
