#pragma once
#include "catalogue_tenues.hpp"
#include <algorithm>
#include <charconv>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>

namespace rangement {
enum class Tenue { inconnue, inadequate, valide };
enum class Refus { aucun, deja, tenue, inconnue, arme, armeInconnue };

// La sortie et l'annulation d'un choix ne sont jamais soumises aux restrictions.
template<class Eval>
Refus restriction(bool sortie, bool unique, bool autre, bool vetement, Eval lire){
 if(sortie)return Refus::aucun;
 if(unique&&autre)return Refus::deja;
 if(!vetement)return Refus::aucun;
 const auto t=lire();
 return t==Tenue::valide?Refus::aucun:t==Tenue::inadequate?Refus::tenue:Refus::inconnue;
}
inline std::string_view trim(std::string_view v){
 auto start=v.find_first_not_of(" \t\r\n");
 if(start==v.npos)return {};
 return v.substr(start,v.find_last_not_of(" \t\r\n")-start+1);
}
// « 0x<huit chiffres> = valeur ». Rend 0 si la ligne est invalide, et la valeur en minuscules.
inline uint32_t declaration(std::string_view ligne,std::string& valeur){
 const auto sep=ligne.find('=');
 if(sep==ligne.npos)return 0;
 auto id=trim(ligne.substr(0,sep));
 if(id.starts_with("0x")||id.starts_with("0X"))id.remove_prefix(2);
 if(id.size()!=8)return 0;
 uint32_t hash=0;
 const auto r=std::from_chars(id.data(),id.data()+id.size(),hash,16);
 if(r.ec!=std::errc{}||r.ptr!=id.data()+id.size())return 0;
 valeur=trim(ligne.substr(sep+1));
 for(char& c:valeur)if(c>='A'&&c<='Z')c=char(c+32);
 return hash;
}
// Rend faux si la section depasse la place prevue : aucune ligne n'est alors lue.
template<class Ligne> bool lireSection(const char* ini,const char* section,Ligne ligne){
 std::vector<char> buf(32767);
 const auto n=GetPrivateProfileSectionA(section,buf.data(),(DWORD)buf.size(),ini);
 if(n>=buf.size()-2)return false;
 for(const char* s=buf.data();*s;s+=strlen(s)+1)ligne(s);
 return true;
}
inline bool coupeCompatible(std::string_view description){
 const auto sep=description.find(',');
 if(sep==description.npos)return false;
 const auto type=trim(description.substr(0,sep)), coupe=trim(description.substr(sep+1));
 if(coupe!="regular"&&coupe!="long"&&coupe!="sleeveless")return false;
 for(auto nom:{"hoodie","jacket","coat","blazer","windbreaker","bomber","parka","anorak"})
  if(type==nom)return true;
 return false;
}
struct Catalogue {
 // Une declaration explicite de remplacement peut aussi exclure un original.
 std::vector<std::pair<uint32_t,bool>> ajouts;
 bool tronque=false;
 void ajouter(std::string_view ligne){
  std::string valeur;
  if(const auto hash=declaration(ligne,valeur))ajouts.emplace_back(hash,coupeCompatible(valeur));
 }
 void trier(){std::sort(ajouts.begin(),ajouts.end());} // doublon contradictoire : false avant true
 void charger(const char* ini){
  ajouts.clear();
  tronque=!lireSection(ini,"Clothing.Addons",[&](const char* s){ajouter(s);});
  trier();
 }
 bool accepte(uint32_t hash)const{
  if(tronque)return false;
  const auto it=std::lower_bound(ajouts.begin(),ajouts.end(),std::pair{hash,false});
  if(it!=ajouts.end()&&it->first==hash)return it->second;
  return std::binary_search(std::begin(vetements),std::end(vetements),hash);
 }
};
constexpr uint32_t corpsJason=0x28B9713Fu,corpsLucia=0xF31883A7u;
struct Lecture {
 uint32_t corps{},haut{};
 bool ambigu=false;
 void noter(const Catalogue& catalogue,uint32_t item,bool porte){
  if(item==corpsJason||item==corpsLucia){
   if(corps&&corps!=item)ambigu=true;
   corps=item;
  }else if(porte&&catalogue.accepte(item))haut=item;
 }
 Tenue resultat(uint32_t attendu)const{
  if(!attendu||corps!=attendu||ambigu)return Tenue::inconnue;
  return haut?Tenue::valide:Tenue::inadequate;
 }
};
}
