// Inclus par manuel.hpp. Lecture uniquement sur le fil de script.
// Identifiants et format de la garde-robe 1.0.2.1 : VISE, scarlett_runtime.cpp,
// read_player_wardrobe, et wardrobe_logic.hpp. Voir catalogue_tenues.hpp pour la licence.
rangement::Catalogue gardeRobe;
rangement::ArmesAjoutees armesAjoutees;
uint32_t vetementPorte=0,corpsPorte=0; // ceux de la derniere lecture reussie

uint32_t corpsActif(){
 const auto modele=invoke_native(0x6DEF2C9A2589560CULL,p);
 if(modele==0xB7431D4F0C0A634FULL)return rangement::corpsJason;
 if(modele==0xA6B910D64A400959ULL)return rangement::corpsLucia;
 uint64_t args[]={p.a,p.b},out[2]{};
 if(!native(0xC2AFEF69CD5E1C47ULL,args,2,out)||!(out[0]|out[1]))return 0;
 switch((uint32_t)invoke_native(0xE14D40F7F7B2B95DULL,Ped{out[0],out[1]})){
  case 0x072B3FF4u:return rangement::corpsJason;
  case 0xD058819Fu:return rangement::corpsLucia;
  default:return 0;
 }
}
// La categorie d'une piece de tenue, 0 si le jeu n'en donne pas. Meme appel que Kerosene, src/tattoos.cpp (MIT).
uint32_t categorieVetement(uint32_t item){
 const auto c=(uint32_t)invoke_native(0xDD880D8F2B9452E2ULL,item);
 say("TENUE ajoutee %08X categorie %08X",item,c);
 return c;
}
rangement::Tenue tenueActuelle(Record* candidat=nullptr, Record* debardeur=nullptr){
 using rangement::Tenue;
 if(!joueurValide()||gardeRobe.tronque)return Tenue::inconnue;
 const auto attendu=corpsActif();
 if(!attendu)return Tenue::inconnue;
 alignas(16) uint64_t nul[4]{},initial[4]{};
 constexpr uint32_t penderie=0x350BCC77u;
 if(!native_true(0xE7A37576779202C1ULL,inventaire,(void*)nul,penderie,0x3DABBFA7u,(void*)initial))
  return Tenue::inconnue;
 Record racine;
 if(!montage::read(inventaire,{initial[0],initial[1]},racine)||racine.item()!=penderie)return Tenue::inconnue;
 auto examiner=[&](const Record& armoire){
  rangement::Lecture etat;
  uint32_t portes[32]{};unsigned nombre=0;
  Record choix,haut;
  if(armoire.kids()>65536)return Tenue::inconnue; // Leonida Outfitters ajoute plus de 24 000 pieces
  for(uint32_t n=0;n<armoire.kids();++n){
   Record objet;
   if(!montage::child(inventaire,armoire.guid(),n,objet))continue;
   if(objet.fitted())gardeRobe.decouvrir(objet.item(),categorieVetement);
   etat.noter(gardeRobe,objet.item(),objet.fitted());
   if(objet.fitted()&&nombre<32)portes[nombre++]=objet.item();
   if(candidat&&!objet.fitted()&&gardeRobe.accepte(objet.item()))choix=objet;
   if(debardeur&&objet.fitted()&&objet.item()==0xBDFD1079u)haut=objet;
   if(etat.corps&&etat.corps!=attendu)return Tenue::inconnue;
  }
  const auto resultat=etat.resultat(attendu);
  if(resultat!=Tenue::inconnue){
   vetementPorte=etat.haut;corpsPorte=etat.corps;
   if(candidat)*candidat=choix;
   if(debardeur)*debardeur=haut;
   if(resultat==Tenue::inadequate){
    // Pour identifier les ajouts sans scruter le jeu entre deux clics.
    static uint32_t precedent[32]{};
    if(memcmp(precedent,portes,sizeof portes)){
     memcpy(precedent,portes,sizeof portes);
     char ids[32*9+1]{};
     for(unsigned i=0;i<nombre;i++)snprintf(ids+9*i,10," %08X",portes[i]);
     say("TENUE equipee%s",ids);
    }
   }
  }
  return resultat;
 };
 if(auto t=examiner(racine);t!=Tenue::inconnue)return t;
 // La premiere garde-robe peut appartenir a l'autre protagoniste.
 for(int i=0;i<8;i++){
  const auto parent=racine.parent();
  if(!(parent.a|parent.b))break;
  if(!montage::read(inventaire,parent,racine))return Tenue::inconnue;
 }
 if(racine.kids()>64)return Tenue::inconnue;
 for(uint32_t i=0;i<racine.kids();++i){
  Record perso;
  if(!montage::child(inventaire,racine.guid(),i,perso)||perso.item()!=0x4F31C2D3u||perso.kids()>256)continue;
  for(uint32_t j=0;j<perso.kids();++j){
   Record armoire;
   if(!montage::child(inventaire,perso.guid(),j,armoire)||armoire.item()!=penderie||
      armoire.guid()==Guid{initial[0],initial[1]})continue;
   if(auto t=examiner(armoire);t!=Tenue::inconnue)return t;
  }
 }
 return Tenue::inconnue;
}
// L'enregistrement du corps monte, 0 s'il n'est pas lisible. rang : sa place parmi les pieces.
uint32_t corpsMonte(const Guid& id,uint32_t pieces,uint32_t& rang){
 for(rang=0;rang<pieces&&rang<128;++rang){
  Record r;
  if(montage::child(inventaire,id,rang,r)&&r.slot()==rangement::corpsVf5&&r.fitted())return r.item();
 }
 return 0;
}
rangement::Refus jugerArme(uint32_t arme,uint32_t corps){
 using namespace rangement;
 using qmw::Classe;
 if(!optionsRoue.armesCourtes)return Refus::aucun;
 uint32_t group=0;
 bool lu=false;
 auto lireGroupe=[&]{
  if(!lu){group=(uint32_t)invoke_native(0xAE6600DA1235EB35ULL,arme);lu=true;}
  return group;
 };
 if(optionsRoue.categories.ajouts){
  auto classe=qmw::classeModele(arme);
  if(classe==Classe::Autres){
   // Pour les ajouts sans fiche, le groupe fusil ne distingue pas les deux familles.
   switch(lireGroupe()){
    case 0:return Refus::armeInconnue;
    case mitraillette:classe=Classe::Mitraillettes;break;
    case pompe:classe=Classe::FusilsAPompe;break;
    case pistolet:case revolver:classe=Classe::HorsFiltre;break;
    case fusil:classe=Classe::Fusils;break;
    case precision:classe=Classe::FusilsPrecision;break;
    case lanceur:classe=Classe::Lanceurs;break;
   }
  }
  if(optionsRoue.categories.ajoute(classe))return Refus::aucun;
 }
 return armeCourte(arme,armesAjoutees,[&]{return corps;},lireGroupe,
  [&]{return native_true(0x478505F826AA011BULL,arme);});
}
// Verdict garde tant que la roue reste ouverte. Une VF5 coute un appel par releve
// pour voir si son corps a change, les autres armes aucun.
#include "limite_taille.hpp"
struct Verdict { Guid id{}; uint32_t arme=0,corps=0,rang=0; rangement::Refus refus{}; taille::Oeil oeil{}; std::string raison; };
Verdict verdicts[8]{};
rangement::Refus verdictArme(int place,const Record& r){
 auto& v=verdicts[place];
 const bool connu=v.arme==r.item()&&v.id==r.guid();
 if(optionsRoue.limiteTaille){ // les pieces ne changent pas tant que la roue normale reste affichee
  if(connu)return v.refus;
  const auto j=jugerTaille(r.item(),lirePieces(r.item(),r.guid()));
  v={r.guid(),r.item(),0,0,j.refus,j.oeil,dessin::capitals(raisonTaille(j))};
  if(j.montage.arme){
   const auto t=j.montage.mesurer(optionsRoue.mesure.crosseRentree);
   say("TAILLE %08X %d x %d mm refus %d oeil %d : %s",v.arme,t.longueur,t.hauteur,(int)v.refus,(int)v.oeil,v.raison.c_str());
  }
  return v.refus;
 }
 if(r.item()==rangement::vf5 && !optionsRoue.categories.ajoute(qmw::Classe::Mitraillettes)){
  Record c;
  if(connu&&v.corps&&montage::child(inventaire,v.id,v.rang,c)&&c.slot()==rangement::corpsVf5&&
     c.fitted()&&c.item()==v.corps)return v.refus;
  v.corps=corpsMonte(r.guid(),r.kids(),v.rang);
 }else if(connu)return v.refus;
 v.id=r.guid();v.arme=r.item();
 return v.refus=jugerArme(v.arme,v.corps);
}
rangement::Refus limite(const Longue& l){
 // Au moment d'agir, la VF5 est relue : son corps a pu changer depuis le releve.
 if(optionsRoue.armesCourtes&&!l.cachee){
  auto refus=l.refus;
  if(l.arme==rangement::vf5 && !optionsRoue.categories.ajoute(qmw::Classe::Mitraillettes)){
   Record r;uint32_t rang;
   refus=jugerArme(l.arme,montage::read(inventaire,l.id,r)?corpsMonte(l.id,r.kids(),rang):0);
  }
  if(refus!=rangement::Refus::aucun)return refus;
 }
 if(optionsRoue.limiteTaille&&!l.cachee){
  // Au moment d'agir, la tenue et les pieces sont relues.
  lireTenue();
  if(const auto j=jugerTaille(l.arme,lirePieces(l.arme,l.id));j.refus!=rangement::Refus::aucun){verdicts[l.place]={};return j.refus;}
 }
 const bool autre=optionsRoue.uneSeule&&std::any_of(std::begin(longues),std::end(longues),
  [](const Longue& x){return x.cachee;});
 return rangement::restriction(l.cachee,optionsRoue.uneSeule,autre,optionsRoue.vetement,[&]{return optionsRoue.limiteTaille&&!l.cachee?tenueLue.etat:tenueActuelle();});
}
