#pragma once
// La taille d'une arme montee contre celle d'un vetement. Aucun appel au jeu, aucune allocation : seulement des
// recherches dans de petites tables, faites quand l'arme, une piece ou la tenue change. Longueurs en millimetres.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iterator>

namespace taille {
constexpr int rien=-9999; // cette piece ne decide jamais du haut ou du bas de l'arme
enum class Genre : uint8_t { canon, crosse, bouche, chargeur, lunette, mire, manche };
struct Piece {
 uint32_t code; int16_t avant,arriere,rentre,haut,bas; bool lunette; const char* nom;
};
struct Emplacement { uint32_t code; Genre genre; uint8_t usine; uint16_t debut; uint8_t nombre; };
struct Modele { uint32_t arme,corps; int16_t longueur,hauteur,plancherHaut,plancherBas; uint16_t debut; uint8_t nombre; };
// Une arme unique, reconnue a son corps : le modele, un ecart mesure, et ses pieces d'usine, que l'inventaire du jeu ne liste pas.
// Elle ne se modifie pas : une piece montee dessus ne change ni son dessin, ni sa taille.
struct Unique { uint32_t corps,arme; int16_t longueur,hauteur; uint32_t usine[6]; uint32_t crosse; int16_t rentre; };
struct Gabarit { int16_t face,faceLarge,cote,coteLarge; };
enum Coupe : uint8_t { aucune, ouvertCourt, ouvertMoyen, ouvertLong, fermeCourt, fermeMoyen, fermeLong, combinaison };
}
#include "tailles.hpp"

namespace taille {
constexpr int kEmplacements=8;
struct Reglages {
 bool equite=true,vestesCourtes=true,crosseRentree=true,souple=false;
 int longueurOuvert=30,longueurFerme=40,largeur=30,soupleMm=20; // mm
 float soupleOuvert=10,soupleFerme=15; // %
};
struct Lu { uint32_t emplacement,piece; };
struct Taille { int longueur,hauteur; };
constexpr bool courte(Coupe c){return c==ouvertCourt||c==fermeCourt;}
constexpr bool fermee(Coupe c){return c>=fermeCourt;}

inline const Modele* modele(uint32_t arme){
 const auto it=std::lower_bound(std::begin(modeles),std::end(modeles),arme,[](const Modele& m,uint32_t a){return m.arme<a;});
 return it!=std::end(modeles)&&it->arme==arme?&*it:nullptr;
}
inline Coupe coupe(int rang,bool lucia){ // rang dans rangement::vetements
 const auto c=coupes[rang];
 const int voulu=lucia?c>>4:c&15;
 return Coupe(voulu?voulu:lucia?c&15:c>>4);
}
inline Gabarit gabarit(Coupe c,bool lucia,const Reglages& r){
 if(c==combinaison&&!lucia)return gabarits[0][c-1];
 if(!r.equite)return gabarits[lucia][c-1].face?gabarits[lucia][c-1]:gabarits[!lucia][c-1];
 // Meme coupe chez Jason, sinon la veste ouverte de meme longueur.
 const auto g=gabarits[0][c-1];
 return g.face||c<fermeCourt?g:gabarits[0][c-fermeCourt];
}
constexpr bool tient(Taille t,const Gabarit& g,bool ferme,const Reglages& r){
 const auto rectangle=[&](int haut,int large){
  int marge=ferme?r.longueurFerme:r.longueurOuvert;
  if(r.souple)marge=std::max(marge,int(haut*(ferme?r.soupleFerme:r.soupleOuvert)/100)+r.soupleMm);
  haut+=marge;large+=r.largeur;
  return (t.longueur<=haut&&t.hauteur<=large)||(ferme&&t.hauteur<=haut&&t.longueur<=large);
 };
 return rectangle(g.face,g.faceLarge)||rectangle(g.cote,g.coteLarge);
}
// L'arme montee, emplacement par emplacement. mini : ce que la plus petite piece de l'emplacement donnerait.
struct Montage {
 struct Place { const Emplacement* ou; Piece piece{},mini{}; const Piece* nommee=nullptr; };
 const Modele* arme=nullptr;
 int ecartLongueur=0,ecartHauteur=0,n=0;
 std::array<Place,kEmplacements> places{};
 bool fixe=false;     // arme unique : aucune piece ne se change
 uint32_t inconnue=0; // une piece montee dans un emplacement mesure, mais absente de la table

 static const Piece* chercher(const Emplacement& e,uint32_t code){
  for(int i=0;i<e.nombre;++i)if(pieces[e.debut+i].code==code)return &pieces[e.debut+i];
  return nullptr;
 }
 bool lire(uint32_t code,const Lu* lues,int nombre){
  *this={};
  arme=modele(code);
  if(!arme)return false;
  const Unique* unique=nullptr;
  for(int i=0;i<nombre;++i)if(lues[i].emplacement==arme->corps)
   for(const auto& u:uniques)if(u.corps==lues[i].piece)unique=&u;
  fixe=unique!=nullptr;
  if(unique)ecartLongueur=unique->longueur,ecartHauteur=unique->hauteur;
  for(int k=0;k<arme->nombre&&n<kEmplacements;++k){
   const auto& e=emplacements[arme->debut+k];
   auto& p=places[n++];
   p.ou=&e;
   const Piece* montee=nullptr;
   uint32_t lue=0;
   if(!unique)for(int i=0;i<nombre;++i)if(lues[i].emplacement==e.code)lue=lues[i].piece;
   if(lue){
    montee=chercher(e,lue);
    if(!montee&&!inconnue)inconnue=lue;
   }else{
    if(unique){for(auto c:unique->usine)if(c&&!montee)montee=chercher(e,c);}
    else montee=chercher(e,0); // l'emplacement vide, s'il a ete mesure
    if(!montee&&e.usine!=255)montee=&pieces[e.debut+e.usine];
   }
   p.piece=montee?*montee:Piece{0,0,0,0,rien,rien,false,""};
   p.nommee=montee&&montee->code?montee:nullptr;
   if(unique&&montee&&unique->crosse==montee->code)p.piece.rentre=unique->rentre;
   p.mini=p.piece;
   if(unique)continue;
   const auto reduire=[&](const Piece& x){
    p.mini.avant=std::min(p.mini.avant,x.avant);p.mini.arriere=std::min(p.mini.arriere,x.arriere);
    p.mini.rentre=std::min(p.mini.rentre,x.rentre);p.mini.haut=std::min(p.mini.haut,x.haut);
    p.mini.bas=std::min(p.mini.bas,x.bas);
   };
   for(int i=0;i<e.nombre;++i)reduire(pieces[e.debut+i]);
   if(e.usine==255)reduire(Piece{0,0,0,0,rien,rien,false,""});
   p.mini.lunette=false;
  }
  return true;
 }
 // reduites : un bit par emplacement remplace par sa plus petite piece.
 Taille mesurer(bool rentree,unsigned reduites=0)const{
  int l=arme->longueur+ecartLongueur,haut=arme->plancherHaut,bas=arme->plancherBas;
  for(int i=0;i<n;++i){
   const auto& p=reduites>>i&1?places[i].mini:places[i].piece;
   l+=p.avant+(rentree?p.rentre:p.arriere);
   haut=std::max<int>(haut,p.haut);bas=std::max<int>(bas,p.bas);
  }
  return {l,arme->hauteur+ecartHauteur+haut+bas};
 }
};
struct Verdict {
 bool tient=false,impossible=false; // impossible : meme avec les plus petites pieces
 bool longueur=false,hauteur=false; // ce qui depasse
 bool ensemble=false;               // toutes les pieces nommees a la fois, sinon l'une d'elles suffit
 int n=0;
 std::array<int,kEmplacements> fautes{}; // rang dans Montage::places
 int lunette=-1;
};
inline Verdict juger(const Montage& m,const Gabarit& g,bool ferme,const Reglages& r){
 Verdict v;
 for(int i=0;i<m.n;++i)if(m.places[i].piece.lunette)v.lunette=i;
 const auto essai=[&](unsigned reduites){return tient(m.mesurer(r.crosseRentree,reduites),g,ferme,r);};
 const unsigned tout=(1u<<m.n)-1;
 if(essai(0)){v.tient=v.lunette<0;v.impossible=!v.tient&&m.fixe;return v;}
 const auto t=m.mesurer(r.crosseRentree);
 v.longueur=tient({0,t.hauteur},g,ferme,r);
 v.hauteur=tient({t.longueur,0},g,ferme,r);
 if(v.longueur&&v.hauteur)v.hauteur=false; // l'une ou l'autre suffirait : on nomme la longueur
 else if(!v.longueur&&!v.hauteur)v.longueur=v.hauteur=true;
 if(!essai(tout)){v.impossible=true;return v;}
 for(int i=0;i<m.n;++i)if(m.places[i].nommee&&essai(1u<<i))v.fautes[v.n++]=i;
 if(v.n)return v;
 // Aucune seule : enlever de la liste tout ce qui n'est pas necessaire, les plus petits effets d'abord.
 unsigned garde=tout;
 std::array<int,kEmplacements> ordre{},poids{};
 for(int i=0;i<m.n;++i){
  const auto a=m.mesurer(r.crosseRentree,tout&~(1u<<i)),b=m.mesurer(r.crosseRentree,tout);
  ordre[i]=i;poids[i]=a.longueur-b.longueur+a.hauteur-b.hauteur;
  if(!m.places[i].nommee)poids[i]=-1;
 }
 std::sort(ordre.begin(),ordre.begin()+m.n,[&](int a,int b){return poids[a]<poids[b];});
 for(int k=0;k<m.n;++k)if(essai(garde&~(1u<<ordre[k])))garde&=~(1u<<ordre[k]);
 for(int i=0;i<m.n;++i)if(garde>>i&1)v.fautes[v.n++]=i;
 v.ensemble=true;
 return v;
}
enum Oeil { sans, vert, rouge, croix };
inline Oeil oeil(const Verdict& v){return v.tient?vert:v.impossible?croix:rouge;}
// L'oeil d'une piece, l'assemblage etant deja lu avec elle. Rien si une autre bloque deja.
inline Oeil oeilPiece(const Montage& m,const Verdict& v,uint32_t emplacement,bool rentree){
 if(v.tient)return vert;
 if(m.fixe)return sans;
 for(int i=0;i<m.n;++i){
  const auto& p=m.places[i];
  if(p.ou->code!=emplacement)continue;
  if(p.piece.lunette)return rouge;
  if(v.impossible)return sans;
  const auto a=m.mesurer(rentree),b=m.mesurer(rentree,1u<<i);
  return (v.longueur&&a.longueur>b.longueur)||(v.hauteur&&a.hauteur>b.hauteur)?rouge:sans;
 }
 return sans;
}
}
