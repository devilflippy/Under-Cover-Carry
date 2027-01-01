struct Longue {
 int place{};
 uint32_t arme{};
 Guid id{};
 bool cachee=false;
 rangement::Refus refus{}; // armes courtes ou limite de taille, jamais oppose a une reprise
 page::Card carte{},vide{};
 uint64_t adresse=0,racine=0;
};
Longue longues[8]{};
int inventaire;
Longue* attente=nullptr;
uint64_t prochain_releve=0;

bool joueurValide(){
 const auto m=me();
 return m.a==p.a&&m.b==p.b&&montage::inventory(p)==inventaire&&!native_true(0x7736AFC7CCE82124ULL,p,true);
}
bool memeExemplaire(const Longue& l){
 alignas(16) Guid id=l.id;
 Record r;
 return (id.a||id.b)&&montage::read(inventaire,id,r)&&r.item()==l.arme&&r.guid()==id&&
        invoke_native(0xFDC7DDEE3681F2DCULL,inventaire,(void*)&id,false)==1;
}
Guid entreeArme(uint32_t arme,uint32_t emplacement){
 alignas(16) Guid liste{},id{};
 if(native_true(0x1CBF7518D855D957ULL,inventaire,1,(void*)&liste)&&
    native_true(0xE7A37576779202C1ULL,inventaire,(void*)&liste,arme,emplacement,(void*)&id))return id;
 return {};
}
Guid entreeAcquise(uint32_t arme){return entreeArme(arme,0x7A78C04D);}
bool auCoffre(const Longue& l){return entreeArme(l.arme,0xB0D77466)==l.id;}
#ifdef UCC_ESSAI
bool essaiVolees=false; // version d'essai seulement : accepte aussi un exemplaire non achete
bool estAcquise(const Longue& l){return memeExemplaire(l)&&(essaiVolees||entreeAcquise(l.arme)==l.id);}
#else
bool estAcquise(const Longue& l){return memeExemplaire(l)&&entreeAcquise(l.arme)==l.id;}
#endif
bool portee(const Longue& l){return native_true(has,p,l.arme,0,false);}
bool memeExemplairePorte(const Longue& l){
 std::vector<Record> body;
 montage::on_body(p,body);
 bool trouve=false;
 for(const auto& r:body)if(r.item()==l.arme){
  if(!(r.guid()==l.id))return false;
  trouve=true;
 }
 return trouve;
}
unsigned compterAuPremierNiveau(uint32_t arme){
 alignas(16) Guid liste{};
 Record parent;
 if(!native_true(0x1CBF7518D855D957ULL,inventaire,1,(void*)&liste)||
    !montage::read(inventaire,liste,parent)||parent.kids()>256)return ~0u;
 unsigned n=0;
 for(uint32_t i=0;i<parent.kids();++i){
  Record enfant;
  if(montage::child(inventaire,liste,i,enfant)&&enfant.item()==arme)++n;
 }
 return n;
}

bool uniqueApresRangement(const Longue& l){
 if(compterAuPremierNiveau(l.arme)!=1||!estAcquise(l)||!portee(l)||auCoffre(l))return false;
 std::vector<Record> body;montage::on_body(p,body);
 return std::none_of(body.begin(),body.end(),[&](const Record& r){
  return r.item()==l.arme&&!(r.guid()==l.id);
 });
}
#include "lecture_garde_robe.hpp"
bool transfert(Longue& l){
 if(page::screen_id()==page::kTrunkScreen||!joueurValide()||!memeExemplaire(l)||portee(l)==l.cachee)return false;
 alignas(16) Guid id=l.id;
 if(!l.cachee){
  if(!estAcquise(l)||!memeExemplairePorte(l)||limite(l)!=rangement::Refus::aucun)return false;
  if(held()==l.arme){
   // Le jeu garde l'arme en main tant qu'il n'a pas fini de la ranger.
   Record main;
   const bool tenueExacte=montage::in_hand(p,main)&&main.guid()==l.id&&main.item()==l.arme;
   take(0x5595784F); // weaponspec_unarmed_default
   for(int i=0;i<50&&held()==l.arme;++i)g_wait(40);
   g_wait(450);
   for(int i=0;;++i){
    if(page::screen_id()==page::kTrunkScreen||!joueurValide()||held()==l.arme||!estAcquise(l))return false;
    if(portee(l)&&memeExemplairePorte(l)){
     if(i)say("GUID retrouve apres animation %08X attente=%d ms",l.arme,50*i);
     break;
    }
    if(i==10&&tenueExacte&&(held()==0||held()==0x5595784F)&&uniqueApresRangement(l)){
     say("GUID valide en main puis unique %08X",l.arme);break;
    }
    if(i==40){say("GUID non retrouve apres animation %08X portee=%d main=%d held=%08X",l.arme,portee(l),tenueExacte,held());return false;}
    g_wait(50);
   }
  }
  invoke_native(removeToLocker,inventaire,(void*)&id);
 }else{
  // Seul un exemplaire que cette session a rangé peut emprunter cette voie.
  invoke_native(restoreItem,inventaire,(void*)&id);
 }
 g_wait(1250);
 if(!joueurValide()||!memeExemplaire(l)||portee(l)!=l.cachee)return false;
 if(l.cachee&&!memeExemplairePorte(l)){
  if(!uniqueApresRangement(l)||page::screen_id()==page::kTrunkScreen)return false;
  say("Reprise %08X, verification en main",l.arme);
  take(l.arme);
  for(int i=0;i<40;++i){
   if(!joueurValide()||page::screen_id()==page::kTrunkScreen)return false;
   Record main;
   if(montage::in_hand(p,main)&&main.guid()==l.id&&main.item()==l.arme&&estAcquise(l))break;
   if(i==39)return false;
   g_wait(50);
  }
 }
 l.cachee=!l.cachee;
 say("CONFIRME arme %08X cachee=%d guid=%016llX%016llX",l.arme,l.cachee,id.a,id.b);
 return true;
}
void rendreCarte(Longue& l,const page::View& v){
 if(!l.adresse)return;
 if(l.racine==v.root&&l.adresse==v.card[l.place]&&
    page::shows(l.arme,page::peek<uint64_t>(l.adresse+page::kPicture))){
  page::put(l.adresse,l.vide,refreshCard);
 }
 l.adresse=l.racine=0;
}
void nettoyer(){
 page::View v;
 if(normal(v)){for(auto& l:longues)rendreCarte(l,v);}
 else for(auto& l:longues)l.adresse=l.racine=0;
}
// Le jeu reapplique son inventaire au relachement de Tab. Attendre la fin
// de cette operation, sans ecrire dans la liste native ni annuler un R.
rangement::Passage cartesCoffre;
bool passageCoffre=false, rangementVoulu=false;
uint64_t sortieCoffre=0;
// Front de Tab/LB seulement. Le jeu fige sa liste avant l'ecran 5.
bool devantMalleOuverte(){
 alignas(16) uint64_t liste[4]{};
 arme3d::call(0x05DEF27D30079634,{p.a,p.b,(uint64_t)liste});
 const auto n=page::peek<uint32_t>(liste[0]+8);
 if(!n||n>32||page::peek<uint32_t>(liste[0]+16)!=16)return false;
 const auto ici=arme3d::vec(0x6C660BB25792A0F9,{p.a,p.b,1});
 for(uint32_t i=0;i<n;++i){
  Ped v{};
  if(!page::copy(liste[0]+0x28+16ull*i,&v,16)||!(v.a|v.b))continue;
  const auto ar=arme3d::vec(0x4F1ED7B7E7660CD7,{v.a,v.b,arme3d::pair(0,-2.9f),arme3d::pair(0,0)});
  if(!(std::hypot(ici.x-ar.x,ici.y-ar.y)<1.35f&&std::fabs(ici.z-ar.z)<1.6f))continue;
  uint64_t result[2]{};
  arme3d::call(0x098A5D55219FEBD4,{v.a,v.b,5},result);
  const float angle=arme3d::number(result[0]);
  if(angle>.3f&&angle<2.f)return true;
 }
 return false;
}
void preparerMalle(){
 if(!optionsRoue.anticipation)return;
 if(passageCoffre||sortieCoffre||attente||!joueurValide())return;
 if(page::screen_id()==page::kTrunkScreen||!devantMalleOuverte())return;
 for(auto& l:longues){
  // Le GUID de l'acquisition tranche meme si un autre exemplaire existe.
  if(!l.cachee||!estAcquise(l)||portee(l)||auCoffre(l)||
     !native_true(0xD682BA28A7788719ULL,p,l.arme))continue;
  alignas(16) Guid id=l.id;
  invoke_native(restoreItem,inventaire,(void*)&id);
  say("MALLE avant inventaire %08X ecran=%d",l.arme,page::screen_id());
 }
}
bool synchroniserCoffre(int ecran){
 if(ecran==page::kTrunkScreen){
  if(!passageCoffre){
   attente=nullptr;
   prochain_releve=0;
   for(auto& l:longues)l.adresse=l.racine=0;
   passageCoffre=true;
  }
  // Lecture seule. Oublier la carte virtuelle uniquement une fois le
  // choix natif valide, sans restaurer une arme que le joueur a retiree.
  page::View v;
  if(v.find()&&!v.modify()&&page::peek<uint8_t>(v.root+page::kTabWeapon)){
   for(int i=0;i<8;i++){
    const auto& l=longues[i];
    if(!l.cachee||cartesCoffre.vue[i])continue;
    for(int j:{4,6}){
     const auto a=v.card[j];
     const auto pic=page::peek<uint64_t>(a+page::kPicture);
     if(!pic||!page::shows(l.arme,pic))continue;
     cartesCoffre.noter(i,page::peek<uint8_t>(a+page::kVisible)!=0,
                         page::peek<uint8_t>(a+page::kEmpty)!=0,true);
     if(cartesCoffre.vue[i]){say("COFFRE carte native %08X case %d",l.arme,j);break;}
    }
   }
  }
  return true;
 }
 return false;
}
void quitterCoffre(){
 if(!passageCoffre)return;
 passageCoffre=false;
 sortieCoffre=GetTickCount64()+900;
}
void finirCoffre(){
 if(!sortieCoffre||GetTickCount64()<sortieCoffre||passageCoffre)return;
 sortieCoffre=0;
 const auto vues=cartesCoffre;cartesCoffre={};
 const bool tout=rangementVoulu;
 rangementVoulu=false;
 if(!joueurValide())return;
 for(int i=0;i<8;i++){
  auto& l=longues[i];
  if(!l.cachee)continue;
  const bool volontaire=vues.natif(i,tout);
  if(volontaire||memeExemplairePorte(l)||auCoffre(l)){
   say("COFFRE changement natif %08X rangement=%d",l.arme,volontaire);
   l={};continue;
  }
  // Meme sans rappel, respecter les choix natifs et les depots ci-dessus.
  if(!optionsRoue.rappel)continue;
  if(!estAcquise(l)||portee(l)||!native_true(0xD682BA28A7788719ULL,p,l.arme)){
   say("COFFRE retour refuse %08X",l.arme);
   continue;
  }
  alignas(16) Guid id=l.id;
  invoke_native(restoreItem,inventaire,(void*)&id);
  say("COFFRE retour demande %08X guid=%016llX%016llX",l.arme,id.a,id.b);
  // relever efface la carte quand ce GUID exact revient sur le joueur.
 }
}
void relever(const page::View& v){
 std::vector<Record> body;
 montage::on_body(p,body);
 const auto reprise=[&](const Longue& l){
  return std::any_of(body.begin(),body.end(),[&](const Record& r){
   return r.item()==l.arme&&r.guid()==l.id;
  });
 };
 const auto remplacee=[&](const Longue& l){
  const auto a=v.card[l.place];
  const auto pic=page::peek<uint64_t>(a+page::kPicture);
  return pic&&!page::peek<uint8_t>(a+page::kEmpty)&&page::peek<uint8_t>(a+page::kVisible)&&
    !page::shows(l.arme,pic)&&std::any_of(body.begin(),body.end(),[&](const Record& r){
     return page::shows(r.item(),pic);
    });
 };
 const int vers=rangement::permuter(longues,attente,reprise,remplacee,[&](int j){
  return page::peek<uint8_t>(v.card[j]+page::kEmpty)!=0;
 });
 if(vers>=0)say("PERMUTATION %08X case %d vers %d guid=%016llX%016llX",longues[vers].arme,
                10-vers,vers,longues[vers].id.a,longues[vers].id.b);
 for(int i=0;i<8;i++){
  auto& l=longues[i];
  if(l.cachee){
   if(!reprise(l)){
    if(!remplacee(l))continue;
    // Si la roue se remplit en deux temps, attendre une case libre.
    if((i==4||i==6)&&!longues[10-i].cachee&&
       !page::peek<uint8_t>(v.card[10-i]+page::kPicture))continue;
    say("Case %d reprise par une autre arme, ancienne %08X sans place",i,l.arme);
   }
   if(attente==&l)attente=nullptr;
   l={};
  }
  if(attente==&l)continue;
  const auto addr=v.card[i];
  const auto pic=page::peek<uint64_t>(addr+page::kPicture);
  const Guid old=l.id;
  l={};l.place=i;
  if(!pic||!page::peek<uint8_t>(addr+page::kVisible)||page::peek<uint8_t>(addr+page::kEmpty)){suivre(i,"case vide");continue;}
  const Record* match=nullptr;
  for(const Record& r:body){
   if(!page::shows(r.item(),pic))continue;
   if(match&&!(match->guid()==r.guid())){match=nullptr;break;}
   match=&r;
  }
  if(!match){suivre(i,"image sans exemplaire unique lu sur le corps");continue;}
  if(!native_true(0xDCA728E5A6798C28ULL,match->item())){suivre(i,"pas une arme longue",match->item());continue;}
  l.arme=match->item();l.id=match->guid();
  if(!estAcquise(l)){suivre(i,"exemplaire non achete",l.arme,l.id);l={};continue;}
  suivre(i,"trouvee, achetee",l.arme,l.id);
  if(optionsRoue.armesCourtes||optionsRoue.limiteTaille)l.refus=verdictArme(i,*match);
  if(!(old==l.id))say("ACQUISE arme %08X case %d guid=%016llX%016llX",l.arme,i,l.id.a,l.id.b);
 }
}
bool clavier(int action){
 for(int vk:keys.of[action])if(vk>0&&vk<256&&(GetAsyncKeyState(vk)&0x8000))return true;
 return false;
}
bool manetteAction(int action){
 for(int vk:keys.pad[action])if(pad.down(vk))return true;
 return false;
}
// ViceHook retire toute sa couche au premier tour sans dessin, puis met plusieurs images a la remettre.
void garderCouche(){
 if(std::none_of(std::begin(longues),std::end(longues),[](const Longue& l){return l.arme!=0;}))return;
 constexpr float point[]={0,0,.001f,0,0,.001f};
 poly(point,3,0x00000001);
}
void mesurerFenetre(){ // une fois par ouverture : les places de la roue suivent la hauteur, pas la largeur
 RECT r{};
 if(GetClientRect(GetForegroundWindow(),&r)&&r.bottom>0&&r.right>0)dessin::g_ratio=(float)r.right/r.bottom;
}
bool premierPlan(){
 DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);return pid==GetCurrentProcessId();
}
rangement::Apparition apparition;
// Les phrases tiennent dans le trou du bas de la roue, entre les deux cases voisines et au-dessus de celle du bas : jusqu'a quatre
// lignes, puis plus petit. Ne se recalcule que si la phrase change : mesurer un texte n'est pas gratuit.
struct Phrase {
 static constexpr float taille=.018f,large=.240f,pas=.022f; static constexpr int rangs=4;
 std::string texte; int police=-1; std::vector<std::string> lignes; float ecrite=taille;
 void preparer(const std::string& s){
  if(s==texte&&police==dessin::g_font)return;
  texte=s;police=dessin::g_font;lignes=dessin::wrap(s,taille,large,rangs);
  float plus=0;for(const auto& l:lignes)plus=std::max(plus,dessin::width(l.c_str(),taille));
  ecrite=plus>large?taille*large/plus:taille; // la meme taille pour toutes les lignes
 }
 float y(size_t i)const{return (lignes.size()<2?.117f:lignes.size()<4?.106f:.099f)+pas*(float)i+(taille-ecrite)/2;}
};
void ecrirePhrase(const std::string& s){
 static Phrase phrase;
 phrase.preparer(s);
 for(size_t i=0;i<phrase.lignes.size();++i)dessin::text(phrase.lignes[i].c_str(),0,phrase.y(i),phrase.ecrite,dessin::kWhite);
}
// Une sauvegarde rechargee ou un changement de personnage donne un autre joueur, ou un autre inventaire : le mod le suit. Ce que
// l'autre avait cache est mis de cote et lui revient avec lui. N'est appele que roue du jeu a l'ecran, donc partie chargee.
struct Garde { Ped p{}; int inventaire=0; Longue longues[8]{}; };
Garde garde;
void suivreJoueur(){
 const auto m=me();
 if(!(m.a|m.b)||native_true(0x7736AFC7CCE82124ULL,m,true))return;
 const int inv=montage::inventory(m);
 if(!inv||(m.a==p.a&&m.b==p.b&&inv==inventaire))return;
 Garde avant;
 avant.p=p;avant.inventaire=inventaire;
 std::copy(std::begin(longues),std::end(longues),avant.longues);
 const bool revient=garde.p.a==m.a&&garde.p.b==m.b&&garde.inventaire==inv;
 for(int i=0;i<8;++i){
  longues[i]=revient?garde.longues[i]:Longue{};
  longues[i].adresse=longues[i].racine=0;
 }
 const bool aCacher=std::any_of(std::begin(avant.longues),std::end(avant.longues),[](const Longue& l){return l.cachee;});
 if(aCacher)garde=avant;else if(revient)garde={};
 p=m;inventaire=inv;
 attente=nullptr;prochain_releve=0;
 passageCoffre=rangementVoulu=false;sortieCoffre=0;cartesCoffre={};
 for(auto& v:verdicts)v={};
 tenueLue.lue=false;
 startup("player or inventory changed, following the new one");
}
void afficherManuel(page::View& v,bool appui){
 static uint64_t finRefus=0;
 static int caseRefus=-1;
 static rangement::Refus refus{};
 const int focus=page::peek<int>(v.root+page::kFocus);
 if(focus!=caseRefus)finRefus=0;
 const auto now=GetTickCount64();
 const float roue=apparition.roue(now),choisie=std::min(roue,apparition.touche(focus,now));
 const struct Fondu{~Fondu(){dessin::g_opacite=1;}} remettre;
 for(auto& l:longues){
  if(!l.arme)continue;
  const auto a=v.card[l.place];
  if(l.adresse&&(l.adresse!=a||v.root!=l.racine))l.adresse=l.racine=0;
  const auto pic=page::peek<uint64_t>(a+page::kPicture);
  const bool empty=page::peek<uint8_t>(a+page::kEmpty)!=0;
  if(l.cachee){
   if(!empty&&pic&&(!l.adresse||!page::shows(l.arme,pic)))continue;
   if(!l.adresse){
    if(!memeExemplaire(l)||portee(l)||!page::copy(a,l.vide.b,sizeof l.vide))continue;
    l.adresse=a;l.racine=v.root;
   }
  }else{
   if(empty||!pic||!page::shows(l.arme,pic)||!page::peek<uint8_t>(a+page::kVisible))continue;
   if(!page::copy(a,l.carte.b,sizeof l.carte))continue;
  }
  if(focus==l.place&&appui&&(!attente||attente==&l)){
   if(!l.cachee&&!estAcquise(l))continue;
   refus=attente?rangement::Refus::aucun:limite(l);
   if(refus==rangement::Refus::aucun){
    finRefus=0;
    attente=attente?nullptr:&l;
    say("CHOIX %08X attente=%d",l.arme,attente!=nullptr);
   }else{
    say("REFUS %08X raison %d",l.arme,(int)refus);
    caseRefus=focus;
    finRefus=GetTickCount64()+2200;
    if(refus>=rangement::Refus::arme)l.refus=refus,prochain_releve=0; // une piece a change depuis le dernier releve
   }
  }
  const bool masque=l.cachee!=(attente==&l);
  if(l.cachee){
   auto carte=l.carte;
   carte.b[page::kEnabled]=!masque;
   carte.b[page::kTeal]=0;
   page::put(a,carte,refreshCard);
   if(!page::shows(l.arme,page::peek<uint64_t>(a+page::kPicture)))continue;
  }
  const bool impossible=!l.cachee&&attente!=&l&&l.refus!=rangement::Refus::aucun;
  dessin::g_opacite=roue;
  if(optionsRoue.oeil&&roue>0){
   if(masque)badge(l.place,Marque::cachee);
   else if(impossible&&!optionsRoue.limiteTaille)badge(l.place,Marque::croix);
   else if(optionsRoue.limiteTaille&&!l.cachee&&attente!=&l)
    badge(l.place,verdicts[l.place].oeil==taille::vert?Marque::vert:verdicts[l.place].oeil==taille::rouge?Marque::rouge:Marque::croix);
  }
  if(focus!=l.place)continue;
  dessin::g_opacite=choisie;
  if(choisie<=0)continue;
  if(impossible){
   suivreTouche(l.place,"non : refusee par les reglages d'armes");
   if(optionsRoue.limiteTaille)ecrirePhrase(verdicts[l.place].raison);
   else ecrirePhrase(raisonArme[l.refus==rangement::Refus::armeInconnue]);
   continue;
  }
  if(!l.cachee&&finRefus&&GetTickCount64()<finRefus){
   const char* message=refus==rangement::Refus::deja?"One weapon already hidden":
                        refus==rangement::Refus::tenue?"Jacket, coat or hoodie required":"Outfit not recognized";
   ecrirePhrase(dessin::capitals(dessin::words.say(message)));
   continue;
  }
  if(attente&&attente!=&l)suivreTouche(l.place,"non : une autre arme attend la fermeture");
  else suivreTouche(l.place,optionsRoue.raccourcis?"oui":"non : option coupee");
  if(optionsRoue.raccourcis&&(!attente||attente==&l))rangement::afficher({l.place,masque?rangement::Etat::reserve:rangement::Etat::portee,true,false,true,true},keys);
  if(l.cachee||attente==&l){
   const char* texte=attente==&l?(masque?"Hide on close":"Retrieve on close"):"Concealed";
   ecrirePhrase(dessin::capitals(dessin::words.say(texte)));
  }
 }
}
void manuel(){
 for(p=me();!(p.a|p.b);p=me())g_wait(500); // le menu principal peut durer
 g_wait(34500);p=me();
 inventaire=p.a|p.b?montage::inventory(p):0; // pas encore la : suivreJoueur le prendra a la premiere roue
 startup(controller.enabled ? "ready" : "ready (controller disabled)");
 CadenceRoue cadence;
 bool padHeld=false, seenHost=false, seenSony=false;
 bool ouv=false,maintenu=false;
 rangement::Appui appui;
 uint64_t controleCoffre=0;
 for(;;){
  g_wait(0);
  controller.poll(padHeld);
  if(controller.state.lost && keys.on_pad)attente=nullptr; // disconnect is not a request to confirm
  const bool tab=clavier(touches::tenir),lb=manetteAction(touches::tenir);
  padHeld=lb&&!tab;
  if(padHeld){
   const bool hid=controller.state.source>0;
   bool& seen=hid?seenSony:seenHost;
   if(!seen){seen=true;startup(hid?"wheel input: PlayStation HID":"wheel input: ViceHook");}
  }
  const bool armeDissimulee=std::any_of(std::begin(longues),std::end(longues),[](const Longue& l){return l.cachee;});
  const auto maintenant=GetTickCount64();
  if((tab||lb)&&!maintenu&&armeDissimulee&&premierPlan())preparerMalle();
  maintenu=tab||lb;
  if(!tab&&!lb){
   quitterCoffre();
   finirCoffre();
  }else if(passageCoffre||((attente||armeDissimulee)&&maintenant>=controleCoffre)){
   controleCoffre=maintenant+50;
   if(synchroniserCoffre(page::screen_id())){
    page::View coffre;
    if(premierPlan()&&((GetAsyncKeyState('R')&0x8000)||pad.down(manette::X))&&
       coffre.find()&&!coffre.modify())rangementVoulu=true;
    ouv=false;attente=nullptr;continue;
   }
   if(passageCoffre)quitterCoffre();
  }
  if(!tab&&!lb&&!ouv)continue;
  if(!premierPlan()||!joueurValide()){
   if(ouv)nettoyer();
   ouv=false;attente=nullptr;prochain_releve=0;
   page::View roue;
   if((tab||lb)&&premierPlan()&&normal(roue))suivreJoueur();
   continue;
  }
  if(!tab&&!lb){
   nettoyer();ouv=false;prochain_releve=0;
   auto* demande=attente;attente=nullptr;
   if(demande){
    bool coffre=false;
    for(int i=0;i<6&&!coffre;++i){
     g_wait(100);
     coffre=synchroniserCoffre(page::screen_id());
    }
    if(coffre)quitterCoffre();
    if(!coffre&&!transfert(*demande))say("TRANSFERT refuse ou non confirme %08X",demande->arme);
   }
   continue;
  }
  keys.on_pad=lb&&!tab;
  if(keys.on_pad)dessin::g_playstation=controller.state.playstation;
  const bool pressed=keys.on_pad?manetteAction(touches::dissimuler):clavier(touches::dissimuler);
  if(pressed&&!appui.tenu)say("APPUI %s",keys.on_pad?"manette":"clavier");
  if(!ouv){
   appui.normale=false;
   loadLanguage();
   apparition.fermer();
   mesurerFenetre();
   for(auto& v:verdicts)v={};
   tenueLue.lue=false;
  }else garderCouche();
  page::View v;
  if(normal(v)){
   if(optionsRoue.stabiliser && !wheelPaces()){
    cadence.image();
    if(!normal(v)){appui.suivre(false,pressed);continue;}
   }
   const auto now=GetTickCount64();
   if(now>=prochain_releve){relever(v);prochain_releve=now+350;}
   afficherManuel(v,appui.suivre(true,pressed));
  }else{ // Personnaliser peut avoir change les pieces
   appui.suivre(false,pressed);if(ouv)nettoyer();attente=nullptr;prochain_releve=0;
   if(optionsRoue.limiteTaille)for(auto& x:verdicts)x={};
  }
  ouv=true;
 }
}
