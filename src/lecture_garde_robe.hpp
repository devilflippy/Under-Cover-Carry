// Inclus par manuel.hpp. Lecture uniquement sur le fil de script.
// Identifiants et format de la garde-robe 1.0.2.1 : VISE, scarlett_runtime.cpp,
// read_player_wardrobe, et wardrobe_logic.hpp. Voir catalogue_tenues.hpp pour la licence.
rangement::Catalogue gardeRobe;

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
  if(armoire.kids()>8192)return Tenue::inconnue;
  for(uint32_t n=0;n<armoire.kids();++n){
   Record objet;
   if(!montage::child(inventaire,armoire.guid(),n,objet))continue;
   etat.noter(gardeRobe,objet.item(),objet.fitted());
   if(objet.fitted()&&nombre<32)portes[nombre++]=objet.item();
   if(candidat&&!objet.fitted()&&gardeRobe.accepte(objet.item()))choix=objet;
   if(debardeur&&objet.fitted()&&objet.item()==0xBDFD1079u)haut=objet;
   if(etat.corps&&etat.corps!=attendu)return Tenue::inconnue;
  }
  const auto resultat=etat.resultat(attendu);
  if(resultat!=Tenue::inconnue){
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
rangement::Refus limite(const Longue& l){
 const bool autre=optionsRoue.uneSeule&&std::any_of(std::begin(longues),std::end(longues),
  [](const Longue& x){return x.cachee;});
 return rangement::restriction(l.cachee,optionsRoue.uneSeule,autre,optionsRoue.vetement,[]{return tenueActuelle();});
}
