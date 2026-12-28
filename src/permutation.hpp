#pragma once
namespace rangement {
// Une arme deja presente dans les cartes natives est geree par le coffre.
// Conserver cette information meme quand le joueur selectionne Vide.
struct Passage {
 bool vue[8]{};
 void noter(int i,bool visible,bool vide,bool correspond){
  if(i>=0&&i<8&&visible&&!vide&&correspond)vue[i]=true;
 }
 bool natif(int i,bool tout)const{return tout||(i>=0&&i<8&&vue[i]);}
};
// Les deux emplacements d'epaule observes. Ne jamais copier l'adresse
// de la carte remplacee ni son instantane vide dans une autre case.
template<class Arme, class Reprise, class Occupee, class Vide>
int permuter(Arme (&cases)[8], Arme*& attente, Reprise reprise, Occupee occupee, Vide vide){
 for(int i : {4,6}){
  auto& src=cases[i];
  if(!src.cachee||reprise(src)||!occupee(src))continue;
  const int j=10-i;
  auto& dst=cases[j];
  if(attente==&dst||(dst.cachee&&!reprise(dst))||!vide(j))continue;
  dst=src;
  dst.place=j;
  dst.adresse=dst.racine=0;
  dst.vide={};
  if(attente==&src)attente=&dst;
  src={};
  return j;
 }
 return -1;
}
}
