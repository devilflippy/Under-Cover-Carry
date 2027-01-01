// Chaque phrase sous la roue, dans chaque langue, avec les vraies largeurs de la police du jeu : tient-elle entre les cases ?
#undef NDEBUG
#include "../src/carry.cpp"
#include <cassert>
#include <map>
#include <random>
#include <set>
namespace {
HDC dc; HFONT polices[2]; float facteur=1;
float mesure(const char* s,float size,int police){
 wchar_t w[1200];const int n=MultiByteToWideChar(CP_UTF8,0,s,-1,w,1200)-1;
 SelectObject(dc,polices[police==2]);SIZE z{};GetTextExtentPoint32W(dc,w,n,&z);
 return z.cx/1000.f*size*facteur/dessin::g_ratio;
}
}
int main(){
 using rangement::Refus;
 dc=CreateCompatibleDC(nullptr);
 const auto police=[](const wchar_t* nom){return CreateFontW(-1000,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,0,0,nom);};
 polices[0]=police(L"Segoe UI Semibold");polices[1]=police(L"Bahnschrift Condensed");
 wchar_t face[64]{};SelectObject(dc,polices[1]);GetTextFaceW(dc,64,face);
 dessin::g_width=mesure;
 // Repere pris en jeu le 01/01/2027 a 2560x1440 : cette phrase y fait 477 pixels.
 const auto repere=dessin::width("UNABHÄNGIG VON DEN TEILEN ZU LANG FÜR DIESES OUTFIT",.018f);
 facteur=477/1440.f/repere;
 printf("Police %ls, facteur %.3f\n",face,facteur);
 // Toutes les raisons possibles : pieces au hasard sur chaque arme, sous chaque coupe.
 optionsRoue=qmw::Options::depuisIni("mods\\UnderCoverCarry\\UnderCoverCarry.default.ini");
 std::map<std::string,Jugement> raisons;
 std::mt19937 hasard{1};
 for(const auto& m:taille::modeles)for(int tour=0;tour<1500;++tour){
  Pieces x;
  for(int k=0;k<m.nombre;++k){
   const auto& e=taille::emplacements[m.debut+k];
   if(e.nombre&&hasard()%4)x.noter(m,e.code,taille::pieces[e.debut+hasard()%e.nombre].code);
  }
  for(int c=1;c<=7;++c){
   tenueLue={true,rangement::Tenue::valide,taille::Coupe(c),(tour&1)!=0};
   const auto j=jugerTaille(m.arme,x);
   if(j.refus!=Refus::aucun)raisons.try_emplace(raisonTaille(j),j);
  }
 }
 for(auto r:{Refus::tenue,Refus::inconnue,Refus::armeInconnue,Refus::classe,Refus::reglage,Refus::court,Refus::piece}){Jugement j;j.refus=r;raisons.try_emplace(raisonTaille(j),j);}
 assert(raisons.size()>100);
 int fautes=0;
 WIN32_FIND_DATAW f;const auto h=FindFirstFileW(L"mods\\UnderCoverCarry\\Languages\\*.txt",&f);
 assert(h!=INVALID_HANDLE_VALUE);
 do{
  const std::wstring nom=f.cFileName;
  std::string code;for(size_t i=nom.find(L'.')+1;nom[i]!=L'.';++i)code+=(char)nom[i];
  const auto fichier=_wfopen((L"mods\\UnderCoverCarry\\Languages\\"+nom).c_str(),L"r");
  assert(fichier&&dessin::words.speak(fichier)>20);fclose(fichier);
  dessin::g_font=langue::wide(code)?0:2;
  std::set<std::string> phrases;size_t octets=0;
  for(const auto& [_,j]:raisons){const auto s=raisonTaille(j);octets=std::max(octets,s.size());phrases.insert(dessin::capitals(s));}
  for(auto s:{"Short weapons only","Weapon not recognized","One weapon already hidden","Hide on close","Retrieve on close","Concealed"})phrases.insert(dessin::capitals(dessin::words.say(s)));
  float petite=1,page=1;std::string pire;int rangs[5]{};
  for(const auto& s:phrases){
   Phrase p;p.preparer(s);
   ++rangs[p.lignes.size()];
   std::string colle;for(const auto& l:p.lignes){
    if(dessin::width(l.c_str(),p.ecrite)>Phrase::large*1.001f)++fautes,printf("DEBORDE %s\n",l.c_str());
    for(char c:l)if(c!=' ')colle+=c;
   }
   std::string tout;for(char c:s)if(c!=' ')tout+=c;
   assert(colle==tout); // rien de perdu aux coupures
   const float bas=p.y(p.lignes.size()-1)+p.ecrite;
   if(bas>.1957f-.006f)++fautes; // la case du bas commence a .1957
   if(p.ecrite/Phrase::taille<petite)petite=p.ecrite/Phrase::taille,pire=s;
   page=std::min(page,.80f/dessin::width(s.c_str(),.0185f)); // la meme phrase dans Personnaliser, sur une ligne
  }
  printf("%-6s %4zu phrases, 1 a 4 lignes : %d/%d/%d/%d, plus petite %.0f %%, Personnaliser %.0f %%, %zu octets\n  %s\n",code.c_str(),phrases.size(),rangs[1],rangs[2],rangs[3],rangs[4],petite*100,std::min(1.f,page)*100,octets,pire.c_str());
  if(petite<.80f)++fautes;
 }while(FindNextFileW(h,&f));
 FindClose(h);
 printf("Largeurs : %s\n",fautes?"DES PHRASES DEBORDENT":"OK");
 return fautes!=0;
}
