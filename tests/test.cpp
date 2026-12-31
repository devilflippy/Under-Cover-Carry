#include "raccourcis.hpp"
#include <cassert>
#include "permutation.hpp"
#include "options_roue.hpp"
#include "armes_courtes.hpp"
#include <chrono>
#include <map>

namespace {
int shapes, labels;
float left, right, top, bottom;
std::string renderedText;
void reset(){
 shapes=labels=0;renderedText.clear();
 left=top=1;right=bottom=0;
}
void polygon(const float* xy,int n,uint32_t){
 ++shapes;
 for(int i=0;i<n;++i){
  left=std::min(left,xy[i*2]);right=std::max(right,xy[i*2]);
  top=std::min(top,xy[i*2+1]);bottom=std::max(bottom,xy[i*2+1]);
 }
}
}
void checkTranslations() {
    Words table;
    for (const char* locale : {"en","fr","de","it","es","es-mx","pt-br","pl","ru","ja","ko","zh-cn","zh-tw"}) {
        const auto path = std::string("../mods/UnderCoverCarry/Languages/UnderCoverCarry.") + locale + ".txt";
        auto f = fopen(path.c_str(), "r");
        assert(f);
        const int count = table.speak(f);
        fclose(f);
        assert(count >= 23 && (std::string(locale) != "fr" || table.say("Too long: %s") == "Trop longue : %s"));
        for (const char* key : {"Short weapons only", "Weapon not recognized"})
            assert(table.words.count(key) && !table.say(key).empty());
        for (const char* key : {"One weapon already hidden", "Jacket, coat or hoodie required",
                                "Outfit not recognized", "Hide on close", "Retrieve on close", "Concealed"})
            assert(table.words.count(key) && !table.say(key).empty());
        assert(table.say("missing key") == "missing key");
    }
}
#include "hote.hpp"
#include <cstring>
#include "montage.hpp"

static void test_game_base() {
    // Read-only checks against a local data buffer, without a running game or either loader.
    static unsigned char* image;
    static size_t calls;
    static std::string message;
    size_t size = 0;
    for (const auto& c : montage::kCode)
        if (size < c.at + sizeof c.bytes) size = c.at + sizeof c.bytes;
    image = static_cast<unsigned char*>(VirtualAlloc(nullptr,size,MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE));
    assert(image);
    for (const auto& c : montage::kCode) memcpy(image+c.at,c.bytes,sizeof c.bytes);
    const auto legacy = +[](uint64_t id,const uint64_t*,int,uint64_t* out){
        assert(id == montage::kGameBase);
        ++calls; out[0] = reinterpret_cast<uint64_t>(image); return true;
    };
    const auto log = +[](const char* s){ message = s; };
    const auto bind = [](auto& fn,const char* key){
        assert(strcmp(key,"getGameBase")==0);
        fn = +[]()->void* {return image;}; return true;
    };
    montage::GameImage host{};
    assert(!montage::start(legacy,log,host));
    assert(!calls && !montage::g_base && message.find("missing")!=std::string::npos);
    host.getBase = +[]()->void* {return nullptr;};
    assert(!montage::start(legacy,log,host));
    assert(!calls && !montage::g_base && message.find("null")!=std::string::npos);
    host.bind(bind,false);
    assert(montage::start(legacy,log,host) && !calls);
    host.bind(bind,true);
    assert(montage::start(legacy,log,host) && !calls);
    host.getBase = nullptr;
    assert(montage::start(legacy,log,host) && calls==1);
    host.getBase = +[]()->void* {return nullptr;};
    assert(montage::start(legacy,log,host) && calls==2);
    host.bind(bind,false);
    for (const auto& c : montage::kCode) {
        image[c.at] ^= 1;
        assert(!montage::start(legacy,log,host));
        assert(!montage::g_base && message.find("unexpected")!=std::string::npos);
        image[c.at] ^= 1;
    }
    assert(calls==2);
    assert(VirtualFree(image,0,MEM_RELEASE));
    image=nullptr;
    montage::g_call=nullptr;
    montage::g_log=nullptr;
}

static void test_host() {
    using namespace hote;
    const auto local = GetModuleHandleW(nullptr);
    const auto other = GetModuleHandleW(L"kernel32.dll");
    assert(local && other && local != other);
    const auto mock = [&](const wchar_t* key) -> HMODULE {
        if (!wcscmp(key, L"ViceHook.dll")) return other;
        return !wcscmp(key, LR"(D:\Test\ViceHook.dll)") ||
               !wcscmp(key, LR"(D:\Test\mods\ViceHook.dll)") ? local : nullptr;
    };
    assert(choose(LR"(D:\Test\Plugins\mod.asi)",mock)==local);
    assert(choose(LR"(D:\Test\mods\mod.asi)",mock)==local);
    assert(choose(LR"(D:\Custom\mod.asi)",mock)==other);
    assert(identify([](const char*){return false;}) == Provider::missing);
    assert(identify([](const char* k){return strcmp(k,"nativeCall") != 0;}) == Provider::missing);
    assert(identify([](const char* k){return strcmp(k,"vise_compat_vicehook_init") != 0;}) == Provider::standalone);
    assert(identify([](const char*){return true;}) == Provider::bridge);
    float (*width)(const char*,float,int) = nullptr;
    assert(!bindWidth([](auto&,const char*){return false;},width));
    assert(bindWidth([](auto&,const char* k){return !strcmp(k,"getTextWidth");},width));
    basicWidth=[](const char*,float size){return size;};
    assert(width("test",1,0)==.74f);
    assert(bindWidth([](auto&,const char* k){return !strcmp(k,"getTextWidthFont");},width));
}
#include "armes_vetements.hpp"
int main(int argc,char** argv){
    test_host();
    test_game_base();

    checkTranslations();
 using namespace rangement;
 dessin::g_poly=polygon;
 dessin::g_text=[](const char* s,float,float,float,uint32_t,int,int){++labels;renderedText+=s;};
 dessin::g_width=[](const char*,float,int){return .009f;};
 touches::Keys keys;
 // Les anciennes lignes PiecePrecedente / PieceSuivante sont ignorees sans erreur.
 keys.load("..\\tests\\reglages-1.0.2.ini",nullptr);
 assert(keys.refused.empty()&&keys.of[touches::dissimuler]==std::vector<int>{'B'}&&
        keys.pad[touches::dissimuler]==std::vector<int>{manette::Down});
 for(int a=0;a<touches::kActions;++a)for(int vk:{(int)'A',(int)'Q',(int)'E'})
  assert(std::count(keys.of[a].begin(),keys.of[a].end(),vk)==0);
 int tests=0;
 if(argc==2){
  Catalogue addon;
  addon.charger(argv[1]);
  // Fichier de test uniquement, identifiants fictifs.
  if(addon.tronque||!addon.accepte(0x1234ABCD)||!addon.accepte(0x1234ABCE)||
     addon.accepte(0x1234ABCF)||addon.accepte(0x1234ABC0)||addon.accepte(0x1234ABC1)||
     !addon.accepte(0x1234ABC2)||addon.accepte(0x0008A1AE))return 1;
  ++tests;
  ArmesAjoutees armes;
  armes.charger(argv[1]);
  assert(armes.scies.size()==1&&armes.scie(0x2234ABCD));++tests;
 }
 // Neuf options indépendantes à la lecture, puis application des dépendances.
 const char* names[]={"Dissimulation","RaccourcisDissimulation","OeilBarre",
                      "RappelCoffre","RappelAnticipeCoffre","AntiClignotement","UneSeuleArme","VetementRequis","ArmesCourtes"};
 auto check=[](qmw::Options o,int bits){
  const bool active=(bits&1)!=0;
  assert(o.dissimulation==active);
  assert(o.raccourcis==(active&&(bits&2)));
  assert(o.oeil==(active&&(bits&4)));
  assert(o.rappel==(active&&(bits&8)));
  assert(o.anticipation==(active&&(bits&8)&&(bits&16)));
  assert(o.stabiliser==bool(bits&32));
  assert(o.uneSeule==(active&&(bits&64)));
  assert(o.vetement==(active&&(bits&128)));
  assert(o.armesCourtes==(active&&(bits&256)));
 };
 for(int bits=0;bits<512;++bits){
  check(qmw::Options::charger([&](const char* key){
   for(int i=0;i<9;++i)if(!strcmp(key,names[i]))return bool(bits&(1<<i));
   assert(false);return false;
  }),bits);++tests;
 }
 if(argc==3){check(qmw::Options::depuisIni(argv[1]),atoi(argv[2]));++tests;}
 if(argc==4){
  assert(strlen(argv[3])==std::size(touches::kPaths));
  int i=0;
  for(auto& path:touches::kPaths){
   const bool expected=argv[3][i++]=='1';
   if(touches::option(argv[1],path.legacy,path.key,!expected)!=expected){
    printf("Erreur INI %s / %s\n",path.branch,path.key);return 1;
   }
   ++tests;
  }
  check(qmw::Options::depuisIni(argv[1]),atoi(argv[2]));++tests;
 }
 for(int i:{4,6}){
  Passage coffre;
  coffre.noter(i,false,false,true);coffre.noter(i,true,true,true);coffre.noter(i,true,false,false);
  assert(!coffre.natif(i,false));++tests;
  coffre.noter(i,true,false,true);coffre.noter(i,true,true,false);
  assert(coffre.natif(i,false)&&!coffre.natif(10-i,false));++tests;
  coffre.noter(10-i,true,false,true);
  assert(coffre.natif(4,false)&&coffre.natif(6,false));++tests;
  coffre={};
  assert(!coffre.natif(i,false)&&coffre.natif(10-i,true));++tests;
 }
 for(int i=0;i<16;++i)for(auto t:{Tenue::inconnue,Tenue::inadequate,Tenue::valide}){
  int lectures=0;
  auto raison=restriction(i&1,i&2,i&4,i&8,[&](){++lectures;return t;});
  const bool limite=(i&6)==6;
  assert(lectures==int(!(i&1)&&!limite&&(i&8)));
  assert(raison==((i&1)?Refus::aucun:limite?Refus::deja:(!(i&8)||t==Tenue::valide)?Refus::aucun:
                   t==Tenue::inconnue?Refus::inconnue:Refus::tenue));++tests;
 }
 Catalogue wardrobe;
 assert(wardrobe.accepte(0x0008A1AE)&&std::is_sorted(std::begin(vetements),std::end(vetements)));++tests;
 wardrobe.ajouter("0x1234ABCD = Jacket, Regular");
 wardrobe.ajouter("1234ABCE=hoodie,cropped");
 wardrobe.ajouter("1234ABCF=Hoodie, Sleeveless");
 wardrobe.ajouter("1234ABC0=coat,long");
 wardrobe.ajouter("1234ABC1=tee,regular");
 wardrobe.ajouter("1234ABC2=jacket");
 wardrobe.ajouter("0008A1AE=jacket,cropped");
 wardrobe.trier();
 assert(!wardrobe.accepte(0x0008A1AE)&&wardrobe.accepte(0x1234ABCD)&&wardrobe.accepte(0x1234ABC0));++tests;
 assert(!wardrobe.accepte(0x1234ABCE)&&wardrobe.accepte(0x1234ABCF)&&!wardrobe.accepte(0x1234ABC1)&&!wardrobe.accepte(0x1234ABC2));++tests;
 Lecture lecture;
 lecture.noter(wardrobe,corpsLucia,true);lecture.noter(wardrobe,0x1234ABCD,false);
 assert(lecture.resultat(corpsLucia)==Tenue::inadequate);++tests;
 lecture.noter(wardrobe,0x1234ABCD,true);
 assert(lecture.resultat(corpsLucia)==Tenue::valide&&lecture.resultat(corpsJason)==Tenue::inconnue);++tests;
 wardrobe.ajouter("1234ABCD=coat,short");wardrobe.trier();assert(!wardrobe.accepte(0x1234ABCD));++tests;
 struct Arme {int place,id;bool cachee;int adresse,racine,vide;};
 for(int i:{4,6})for(int cas=0;cas<7;++cas){
  const int j=10-i;
  Arme a[8]{};
  a[i]={i,10,true,11,12,13};
  a[j]={j,20,cas==1||cas==2,0,0,0};
  Arme* choix=cas==3?&a[i]:cas==4?&a[j]:nullptr;
  const int vers=permuter(a,choix,[&](const Arme& x){return x.id==20&&cas==2;},
      [&](const Arme& x){return x.id==10&&cas!=5;},[&](int k){return k==j&&cas!=6;});
  if(cas==0||cas==2||cas==3){
   assert(vers==j&&!a[i].cachee&&a[j].cachee&&a[j].id==10&&a[j].place==j);
   assert(!a[j].adresse&&!a[j].racine&&!a[j].vide);
   if(cas==3)assert(choix==&a[j]);
  }else assert(vers==-1&&a[i].id==10&&a[j].id==20);
  ++tests;
 }
 for(bool pad:{false,true})for(int i=0;i<8;i++){
  keys.on_pad=pad;
  for(auto c:{Case{i,Etat::vide,true,true,false,true},Case{i,Etat::vide,true,false,true,true},
              Case{i,Etat::portee,true,true,true,true},Case{i,Etat::reserve,true,true,true,true},
              Case{i,Etat::portee,false,false,true,true},Case{i,Etat::portee,true,false,false,true},
              Case{i,Etat::portee,true,false,true,false},Case{8,Etat::portee,true,false,true,true}}){
   reset();assert(!afficher(c,keys)&&!shapes&&!labels);++tests;
  }
  for(auto e:{Etat::portee,Etat::reserve}){
   reset();assert(afficher({i,e,true,false,true,e==Etat::portee},keys));
   assert(pad?(shapes>1&&renderedText.empty()):(shapes==1&&renderedText=="B"));
   const auto& [cx,cy]=positions[i];
   const float w=1/dessin::g_ratio;
   // dans la case, sur la bande des munitions, a droite des chiffres
   assert(left>dessin::sx(cx)+.050f*w&&right<dessin::sx(cx+.0876f));
   assert(top>dessin::sy(cy+.0265f)&&bottom<dessin::sy(cy+.0565f));
   assert(std::abs((top+bottom)/2-dessin::sy(cy+bande))<.0001f);
   ++tests;
  }
 }
 keys.on_pad=false;
 keys.set(touches::dissimuler,"X",nullptr);
 reset();assert(afficher({4,Etat::reserve,true,false,true,false},keys)&&renderedText=="X");++tests;
 dessin::g_width=[](const char* t,float size,int){return strlen(t)*size*.42f/dessin::g_ratio;};
 for(const char* nom:{"Backspace","Space","F12","Mouse4","Mouse2"}){ // un nom long ne couvre pas les chiffres
  keys.set(touches::dissimuler,nom,nullptr);
  reset();assert(afficher({4,Etat::portee,true,false,true,true},keys)&&left>dessin::sx(.050f)&&right<dessin::sx(.0876f));++tests;
 }
 keys.set(touches::dissimuler,"Aucune",nullptr);
 reset();assert(!afficher({4,Etat::portee,true,false,true,true},keys)&&!labels&&!shapes);++tests;
 tests+=armesCourtesTest();
 tests+=vetementsTest();
 printf("Raccourcis : %d controles OK\n",tests);
}
