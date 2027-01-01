// Inclus par inventory.hpp, apres la lecture de la garde-robe. Tout tourne sur le fil de script, roue ouverte seulement :
// la tenue est lue une fois par ouverture, les pieces d'une arme une fois par arme. Rien par image, rien roue fermee.
rangement::Exceptions exceptions;
struct TenueLue { bool lue=false; rangement::Tenue etat{}; taille::Coupe coupe{}; bool lucia=false; } tenueLue;
#ifdef UCC_ESSAI
int essaiCoupe=0; // version d'essai seulement : la coupe a supposer quand l'essai n'a pas pu mettre sa veste
#endif
void lireTenue(){
 tenueLue={true,tenueActuelle(),taille::aucune,corpsPorte==rangement::corpsLucia};
 if(tenueLue.etat==rangement::Tenue::valide)tenueLue.coupe=gardeRobe.coupe(vetementPorte,tenueLue.lucia);
#ifdef UCC_ESSAI
 if(essaiCoupe)tenueLue.etat=rangement::Tenue::valide,tenueLue.coupe=taille::Coupe(essaiCoupe);
#endif
 say("TAILLE tenue %08X etat %d coupe %d",vetementPorte,(int)tenueLue.etat,(int)tenueLue.coupe);
}
struct Pieces {
 taille::Lu lues[taille::kEmplacements+1]{}; int n=0;
 void poser(uint32_t emplacement,uint32_t piece){
  for(int i=0;i<n;++i)if(lues[i].emplacement==emplacement){lues[i].piece=piece;return;}
  if(n<(int)std::size(lues))lues[n++]={emplacement,piece};
 }
 // Seulement le corps et les emplacements qui changent la taille ; la peinture, la lampe et la detente sont ignorees.
 void noter(const taille::Modele& m,uint32_t emplacement,uint32_t piece){
  bool utile=emplacement==m.corps;
  for(int k=0;k<m.nombre;++k)utile|=taille::emplacements[m.debut+k].code==emplacement;
  if(utile)poser(emplacement,piece);
 }
};
// Les pieces montees, puis celles choisies dans Quick Mount Wheel et pas encore posees.
Pieces lirePieces(uint32_t arme,const Guid& id){
 Pieces r;
 const auto* m=taille::modele(arme);
 if(!m)return r;
 for(const auto& piece:montage::parts(inventaire,id))if(piece.fitted())r.noter(*m,piece.slot(),piece.item());
 static const auto roue=GetModuleHandleW(L"QuickMountWheel.asi");
 static const auto attendues=roue?reinterpret_cast<int(*)(const Guid*,uint32_t*,int)>(GetProcAddress(roue,"QmwPendingParts")):nullptr;
 if(attendues){
  alignas(16) const Guid g=id;
  uint32_t paires[32];
  const int n=attendues(&g,paires,16);
  for(int i=0;i<n&&i<16;++i)r.noter(*m,paires[2*i],paires[2*i+1]);
 }
 return r;
}
struct Jugement { rangement::Refus refus{}; taille::Oeil oeil=taille::vert; taille::Montage montage{}; taille::Verdict verdict{}; };
Jugement jugerTaille(uint32_t arme,const Pieces& lu){
 using rangement::Refus;
 using qmw::Classe;
 Jugement j;
 const auto non=[&](Refus r,taille::Oeil o=taille::croix){j.refus=r;j.oeil=o;return j;};
 const int exception=exceptions.de(arme);
 if(exception<0)return non(Refus::reglage);
 const bool mesuree=j.montage.lire(arme,lu.lues,lu.n);
 if(!mesuree&&!exception){
  // Pistolets et armes de mods. Les mitrailleuses, lanceurs, fusils et armes speciales du jeu sont toujours refuses.
  const auto classe=qmw::classeModele(arme);
  if(classe!=Classe::HorsFiltre&&classe!=Classe::Autres&&classe!=Classe::Mitraillettes)return non(Refus::classe);
  if(classe==Classe::Autres){
   const auto r=armeCourte(arme,armesAjoutees,[]{return 0u;},
    [&]{return (uint32_t)invoke_native(0xAE6600DA1235EB35ULL,arme);},[&]{return native_true(0x478505F826AA011BULL,arme);});
   if(r!=Refus::aucun)return non(r==Refus::arme?Refus::classe:r);
  }
 }
 if(optionsRoue.vetement){
  if(!tenueLue.lue)lireTenue();
  if(tenueLue.etat==rangement::Tenue::inadequate)return non(Refus::tenue);
  if(tenueLue.etat!=rangement::Tenue::valide)return non(Refus::inconnue);
  if(!optionsRoue.mesure.vestesCourtes&&taille::courte(tenueLue.coupe))return non(Refus::court);
 }
 if(!mesuree)return j;
 auto& m=j.montage;
 // Sans vetement exige, ou pour une arme toujours acceptee, la place n'est pas comptee. Une lunette reste refusee.
 if(exception>0||!optionsRoue.vetement){
  for(int i=0;i<m.n;++i)if(m.places[i].piece.lunette){j.verdict.lunette=i;return non(Refus::lunette,taille::rouge);}
  return j;
 }
 if(m.inconnue)return non(Refus::piece,taille::rouge);
 const auto& r=optionsRoue.mesure;
 j.verdict=taille::juger(m,taille::gabarit(tenueLue.coupe,tenueLue.lucia,r),taille::fermee(tenueLue.coupe),r);
 j.oeil=taille::oeil(j.verdict);
 if(!j.verdict.tient)j.refus=j.verdict.lunette>=0&&!j.verdict.longueur&&!j.verdict.hauteur?Refus::lunette:Refus::taille;
 return j;
}
// ---- les textes. %s : la ou les pieces en cause.
std::string placer(const char* cle,const std::string& quoi){
 auto s=dessin::words.say(cle);
 if(const auto i=s.find("%s");i!=s.npos)s.replace(i,2,quoi);
 return s;
}
std::string nomPiece(const taille::Montage::Place& place){
 using taille::Genre;
 constexpr const char* genres[]={"Barrel","Stock","Muzzle device","Magazine","Optic","Sights","Carry handle"};
 constexpr const char* avec[]={"Barrel %s","Stock %s",nullptr,"Magazine %s",nullptr,"Sights %s","Carry handle %s"};
 const int g=(int)place.ou->genre;
 const std::string nom=place.nommee?place.nommee->nom:"";
 if(nom.empty())return dessin::words.say(genres[g]);
 std::string dit;
 if(const auto pouce=nom.find("\" ");pouce!=nom.npos)dit=nom.substr(0,pouce+2)+dessin::words.say(nom.substr(pouce+2)); // 10.5" Short
 else if(place.ou->genre==Genre::crosse&&nom=="Light")dit=dessin::words.say("Light (stock)"); // « Light » est deja la lampe
 else dit=dessin::words.say(nom);
 if(place.ou->genre==Genre::mire&&nom!="Standard"&&nom!="Tactical")return dit; // « Folding » se dit deja « mires rabattables »
 // Une crosse deja comptee rentree et encore trop longue : le dire, sinon on la croit comptee ouverte.
 if(place.ou->genre==Genre::crosse&&optionsRoue.mesure.crosseRentree&&place.piece.rentre<place.piece.arriere)return placer("Stock %s, even collapsed",dit);
 return avec[g]?placer(avec[g],dit):dit;
}
std::string raisonTaille(const Jugement& j){
 using rangement::Refus;
 const auto dire=[](const char* s){return dessin::words.say(s);};
 const auto& v=j.verdict;
 switch(j.refus){
  case Refus::aucun:return {};
  case Refus::tenue:return dire("Jacket, coat or hoodie required");
  case Refus::inconnue:return dire("Outfit not recognized");
  case Refus::armeInconnue:return dire("Weapon not recognized");
  case Refus::classe:return dire("This weapon type cannot be hidden");
  case Refus::reglage:return dire("Refused in your settings");
  case Refus::court:return dire("This jacket is too short");
  case Refus::piece:return dire("One part has no known size");
  default:break;
 }
 std::string s;
 if(v.lunette>=0)s=placer("Scope not allowed: %s",nomPiece(j.montage.places[v.lunette]));
 if(j.refus!=Refus::taille)return s;
 if(!s.empty())s+=". ";
 const int quoi=v.longueur&&v.hauteur?2:v.hauteur;
 if(v.impossible){
  constexpr const char* sans[]={"Too long for this outfit, whatever the parts","Too tall for this outfit, whatever the parts","Too big for this outfit, whatever the parts"};
  constexpr const char* fixe[]={"Unique weapon too long for this outfit","Unique weapon too tall for this outfit","Unique weapon too big for this outfit"};
  return s+dire((j.montage.fixe?fixe:sans)[quoi]);
 }
 std::string noms;
 for(int i=0;i<v.n;++i){
  if(i)noms+=v.ensemble?" + ":" "+dire("or")+" ";
  noms+=nomPiece(j.montage.places[v.fautes[i]]);
 }
 constexpr const char* avec[]={"Too long: %s","Too tall: %s","Too long and too tall: %s"};
 constexpr const char* choix[]={"Too long: %s, change just one","Too tall: %s, change just one","Too long and too tall: %s, change just one"};
 return s+placer((v.ensemble||v.n<2?avec:choix)[quoi],noms);
}
