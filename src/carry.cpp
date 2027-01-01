// SPDX-FileCopyrightText: 2026 DevilFlippy
// SPDX-License-Identifier: GPL-3.0-only
#include "words.hpp"
#include "langue.hpp"
#include "cadence.hpp"
#include <utility>
#include <windows.h>
#include "hote.hpp"
#include "modfiles.hpp"
#include "controller_hid.hpp"
#include <algorithm>
#include <cmath>
#include <type_traits>
#include "montage.hpp"
#include "page.hpp"
#include "vehicle.hpp"
#include "raccourcis.hpp"
#include "permutation.hpp"
#include "options_roue.hpp"
#include "armes_courtes.hpp"
#include "menu_rows.hpp"
namespace {
void (*g_wait)(DWORD);void (*g_init)(uint64_t);void (*g_push)(uint64_t);uint64_t* (*g_call)();
bool native(uint64_t id, const uint64_t* args, int n, uint64_t out[2]) {
    g_init(id);
    for (int i = 0; i < n; ++i) g_push(args[i]);
    const uint64_t* r = g_call();
    if (r) out[0] = r[0], out[1] = r[1];
    return r != nullptr;
}
constexpr uint64_t kPlayerPed = 0x6471F11FF69D8A77;
constexpr float kInner = .035f, kOuter = .10f;

montage::Ped me() {
    g_init(kPlayerPed);
    const uint64_t* p = g_call();
    return p ? montage::Ped{p[0], p[1]} : montage::Ped{};
}

using montage::Ped;
using montage::invoke_native;
using montage::native_true;
using montage::peek;
constexpr uint64_t conceal=0x4EE5B0CDE747CC22ULL,eligible=0x86E1DE5EAF482B6FULL,has=0x770BD74372134FD0ULL;
alignas(16) Ped p;
void take(uint32_t w){invoke_native(montage::kTake,p,w,true,0,false,false,0);}
uint32_t held(){return (uint32_t)invoke_native(montage::kHeld,p);}
using montage::Guid;
using montage::Record;
constexpr uint64_t removeToLocker=0x462AB879AFF3BBB1ULL,restoreItem=0xD7510256C5C1AE15ULL;
void (*poly)(const float*,int,uint32_t);
enum class Marque { cachee, croix, vert, rouge };
void badge(int place,Marque marque){
 if(place<0||place>=8)return;
 const float cx=rangement::coinOeil+rangement::positions[place][0],cy=dessin::sy(rangement::bande+rangement::positions[place][1]);
 auto draw=[cx,cy](float* a,int n,uint32_t c){
  for(int i=0;i<n;++i){a[2*i]=dessin::sx(cx+a[2*i]*.001f);a[2*i+1]=cy+a[2*i+1]*.001f;}
  poly(a,n,dessin::fondu(c));
 };
 constexpr uint32_t black=0x080808ff,white=0xffffffff,red=0xe0303cff,green=0x35c46aff;
 for(int j:{0,1}){
  float xy[52];
  for(int i=0;i<26;++i){
   float x=(i<=12?i:25-i)/6.f-1;
   xy[i*2]=x*(14-2*j);xy[i*2+1]=(i<=12?-1:1)*(9-1.6f*j)*(1-x*x);
  }
  draw(xy,26,!j?black:marque==Marque::vert?green:marque==Marque::rouge?red:white);
 }
 auto dot=[&](float x,float y,float r,uint32_t c){
  float xy[40];for(int i=0;i<20;++i){float a=i*.31415927f;xy[i*2]=x+r*cosf(a);xy[i*2+1]=y+r*sinf(a);}
  draw(xy,20,c);
 };
 dot(0,0,5.7f,black);
 // Vert : peut etre cachee. Rouge : une piece l'en empeche. Un trait blanc : cachee. Une croix rouge : refusee.
 if(marque==Marque::vert||marque==Marque::rouge){dot(-1.7f,-1.7f,1.6f,white);return;}
 const bool impossible=marque==Marque::croix;
 for(int j:{0,1})for(float s:{1.f,-1.f}){
  if(s<0&&!impossible)break;
  float r=j?1.38f:3.f,d=.7071f*r,k=8.5f;
  float xy[]={-k-d,k-d,k-d,-k-d,k+d,-k+d,-k+d,k+d};
  if(s<0)for(int i=0;i<4;++i){const float x=xy[2*i];xy[2*i]=-xy[2*i+1];xy[2*i+1]=x;} // quart de tour, meme sens de trace
  uint32_t c=!j?black:impossible?red:white;draw(xy,4,c);dot(s*k,-k,r,c);dot(-s*k,k,r,c);
 }
}
void refreshCard(uint64_t a){
 const uint64_t args[]={page::kRoot,a};uint64_t out[2]={};native(page::kObject,args,2,out);
}
bool normal(page::View& v){
 return v.find() && page::screen_id()==4 && !v.modify() && page::peek<uint8_t>(v.root+page::kTabWeapon);
}
touches::Keys keys;
manette::ControllerInput<> controller;
const auto& pad = controller.state.pad;
qmw::Options optionsRoue{};

// Emit startup diagnostics to the selected host only. No per-frame or direct file logging.
montage::GameImage gameImage;
void (*hostLog)(const char*) = nullptr;
void startup(const char* message) {
    char line[512];
    snprintf(line, sizeof line, "UnderCoverCarry [%s]: %s", gameImage.bridge ? "VISE bridge" : "standalone", message);
    if (hostLog) hostLog(line);
    else { OutputDebugStringA(line); OutputDebugStringA("\n"); }
}
#ifdef UCC_ESSAI
#include "journal_essai.hpp"
#else
inline void say(const char*,...) {}
inline void suivre(int,const char*,uint32_t=0,Guid={}) {}
inline void suivreTouche(int,const char*) {}
#endif
char ini[MAX_PATH]{};
modfiles::Files files;
std::string raisonArme[2]; // prets a l'affichage, refaits seulement si la langue change
void loadLanguage(){
    std::string lang=settings::text(ini,"General","Language");
    if(!langue::plain(lang)||!_stricmp(lang.c_str(),"auto")){
        uint64_t out[2]{};
        native(langue::kGame,nullptr,0,out);
        lang=langue::of_game((uint32_t)out[0],langue::of_windows(GetUserDefaultUILanguage()));
    }
    static std::string loaded;
    if(lang==loaded)return;
    loaded=lang;
    dessin::words.words.clear();
    dessin::g_font=2;
    for(const auto& c:langue::files(lang)){
        const auto path=files.language(c);
        if(auto f=_wfopen(path.c_str(),L"r")){
            dessin::words.speak(f);
            fclose(f);
            dessin::g_font=langue::wide(c)?0:2;
            break;
        }
    }
    raisonArme[0]=dessin::capitals(dessin::words.say("Short weapons only"));
    raisonArme[1]=dessin::capitals(dessin::words.say("Weapon not recognized"));
}
bool wheelPaces(){
    static const auto wheel=GetModuleHandleW(L"QuickMountWheel.asi");
    static const auto pace=wheel?reinterpret_cast<BOOL(*)()>(GetProcAddress(wheel,"QmwPacesWheel")):nullptr;
    return pace && pace();
}
#include "inventory.hpp"
bool enMarche=false; // le script a lu ses options
void chargerCommandes(){ // les listes ajoutees a la main, la manette et les touches
 gardeRobe.regle=rangement::Ajoutes(optionsRoue.vetementsAjoutes);
 if(optionsRoue.vetement)gardeRobe.charger(ini);
 if(optionsRoue.armesCourtes||optionsRoue.limiteTaille)armesAjoutees.charger(ini);
 if(optionsRoue.limiteTaille)exceptions.charger(ini);
 controller.configure(settings::flag(ini,"Controller","Enabled"),ini);
 keys.load(ini,GetKeyboardLayout(GetWindowThreadProcessId(GetForegroundWindow(),nullptr)));
}
void changerOptions(const char*,const char*){ // une ligne de la page de Kerosene vient de changer, sur le meme fil que script()
 if(!enMarche)return;
 auto o=qmw::Options::depuisIni(ini);
 if(!o.dissimulation)return; // au prochain lancement : une arme cachee doit pouvoir revenir
 o.rappel=optionsRoue.rappel;o.anticipation=optionsRoue.anticipation;
 optionsRoue=o;
 chargerCommandes();
 for(auto& v:verdicts)v={};
}
const kerosene::Host kKerosene={"devilflippy.undercovercarry","Under Cover Carry","1.2.0",ini,
 [](const std::string& t){return dessin::words.say(t);},
 []{return std::vector<kerosene::Row>(std::begin(menu::kRows),std::end(menu::kRows));},
 [](const char* section,const char*,const std::string& typed){return touches::known(typed,!strcmp(section,"Controller"));},
 changerOptions};
void script(){
 g_wait(2000);
 optionsRoue=qmw::Options::depuisIni(ini);
 if(!optionsRoue.dissimulation){startup("disabled in configuration");return;}
 chargerCommandes();
 enMarche=true;
 if(!montage::start(native,startup,gameImage))return;
 if(!page::start(montage::g_base)){startup("incompatible wheel UI code");return;}
 {
 constexpr unsigned char sig[]={0xb8,0x11,5,0,0,0x48,0x8d,0x15,0x84,3,0xc8,5};
 constexpr unsigned char sig2[]={0x56,0x57,0x53,0x48,0x83,0xec,0x20,0x48,0x8d,0x1d,0xc2,0x23,0xf6,8};
  unsigned char a[sizeof sig], b[sizeof sig2];
  if(!page::copy(montage::g_base+0x4f3f020,a,sizeof a)||memcmp(a,sig,sizeof sig)||
     !page::copy(montage::g_base+0x81ac0,b,sizeof b)||memcmp(b,sig2,sizeof sig2)){
   startup("concealment code unreadable or incompatible");return;
  }
  startup("1.2.0: waiting for player and inventory");
  manuel();
 }
}
}
KEROSENE_ADDON_MANIFEST("devilflippy.undercovercarry","Under Cover Carry","1.2.0",1);
extern "C" KEROSENE_EXPORT int32_t KEROSENE_CALL kerosene_addon_info(KeroseneAddonInfoV1* out){return kerosene::info(out,kKerosene);}
extern "C" KEROSENE_EXPORT int32_t KEROSENE_CALL kerosene_addon_init(const KeroseneApiV1* api){
 if(!g_init||!g_call)return KEROSENE_ERROR; // le mod lui-meme n'a pas pu demarrer
 loadLanguage();
 return kerosene::start(api,kKerosene);
}
extern "C" KEROSENE_EXPORT void KEROSENE_CALL kerosene_addon_shutdown(void){kerosene::stop();}

// VISE detects dynamically bound ViceHook HUD clients by this optional
// callback (cf54652c). DllMain still registers the script once for loaders
// without callbacks. Do not call natives or register a second script here.
extern "C" __declspec(dllexport) void ViceHookOnLoad() {
    OutputDebugStringA("UnderCoverCarry: ViceHookOnLoad received.\n");
}

BOOL WINAPI DllMain(HINSTANCE self,DWORD reason,LPVOID){
 if(reason!=DLL_PROCESS_ATTACH)return TRUE;

 wchar_t path[MAX_PATH]{};
 auto length=GetModuleFileNameW(self,path,MAX_PATH);
 if(length==0||length>=MAX_PATH)return FALSE;
 wchar_t* ext=wcsrchr(path,L'.');
 if(!ext || wcslen(ext)!=4)return FALSE;
 files.init(path);
 const auto config=files.config();
 BOOL lost=FALSE;
 if(!WideCharToMultiByte(CP_ACP,0,config.c_str(),-1,ini,sizeof ini,nullptr,&lost)||lost)return FALSE;
 settings::upgrade(ini,config,files.model(),L"1.2.0");
 const hote::Api from(path);
 gameImage.bind(from,from.provider==hote::Provider::bridge);
 from(hostLog,"logLine");
 OutputDebugStringA("UnderCoverCarry ViceHook: ");
 OutputDebugStringA(from.name());
 OutputDebugStringA("\n");
 void (*add)(HMODULE,void(*)());
 if(!from(add,"scriptRegister")||!from(g_wait,"scriptWait")||!from(g_init,"nativeInit")||!from(g_push,"nativePush64")||!from(g_call,"nativeCall")){say("Exports absents");return FALSE;}
 if(!from(poly,"drawPoly"))return FALSE;
 dessin::g_poly=poly;
 if(!from(dessin::g_text,"drawTextFont")||!hote::bindWidth(from,dessin::g_width))return FALSE;
 controller.bind(from);
 add(self,script);return TRUE;
}
#ifdef UCC_ESSAI
extern "C" __declspec(dllexport) void EssaiArmesVolees(BOOL active){
 essaiVolees=active!=0;
 say("OPTION armes volees %d",active);
}
extern "C" __declspec(dllexport) void EssaiTenue(int coupe){ // 0 : la vraie tenue
 essaiCoupe=coupe;tenueLue.lue=false;
 for(auto& v:verdicts)v={};
 say("OPTION tenue supposee %d",coupe);
}
extern "C" __declspec(dllexport) void EssaiArmesCourtes(BOOL active){ // l'essai enchaine les deux reglages en un lancement
 optionsRoue.armesCourtes=active!=0;
 for(auto& v:verdicts)v={};
 say("OPTION armes courtes %d",active);
}
#endif
extern "C" __declspec(dllexport) BOOL QmwHiddenGuid(int slot,uint32_t item,montage::Guid* out){
 if(!out||(slot!=4&&slot!=6))return FALSE;
 const auto& l=longues[slot];
 if(!l.cachee||l.arme!=item||l.place!=slot)return FALSE;
 *out=l.id;
 return TRUE;
}

// ---- pour Quick Mount Wheel : ce module calcule, la roue dessine. Une arme et ses paires { emplacement, piece }.
// Meme fil de script que la roue. Rend 0 quand la limite de taille est coupee : la roue n'affiche alors rien.
namespace {
Pieces paires(uint32_t arme,const uint32_t* deux,int n){
 Pieces r;
 if(const auto* m=taille::modele(arme))for(int i=0;i<n;++i)r.noter(*m,deux[2*i],deux[2*i+1]);
 return r;
}
}
// A l'ouverture de la page : la langue et la tenue. 0 : limite coupee ; 1 : verdicts seulement ; 3 : et les yeux.
extern "C" __declspec(dllexport) int UccConcealOpen(){
 if(!optionsRoue.limiteTaille||!(p.a|p.b)||!joueurValide())return 0;
 loadLanguage();
 tenueLue.lue=false;
 if(optionsRoue.vetement)lireTenue();
 return optionsRoue.oeil?3:1;
}
// 1 vert, 2 rouge, 3 croix. raison : UTF-8, vide si l'arme peut etre cachee.
extern "C" __declspec(dllexport) int UccConcealWeapon(uint32_t arme,const uint32_t* deux,int n,char* raison,int taille){
 if(!optionsRoue.limiteTaille||!deux||n<0||n>256)return 0;
 const auto j=jugerTaille(arme,paires(arme,deux,n));
 if(raison&&taille>0)snprintf(raison,taille,"%s",raisonTaille(j).c_str());
 return j.oeil;
}
// La meme arme avec cette piece a la place de celle de son emplacement. 0 : cette piece n'y change rien.
extern "C" __declspec(dllexport) int UccConcealPart(uint32_t arme,const uint32_t* deux,int n,uint32_t emplacement,uint32_t piece){
 using rangement::Refus;
 if(!optionsRoue.limiteTaille||!deux||n<0||n>256)return 0;
 auto lu=paires(arme,deux,n);
 if(const auto* m=taille::modele(arme))lu.noter(*m,emplacement,piece);
 const auto j=jugerTaille(arme,lu);
 switch(j.refus){
  case Refus::aucun:return taille::vert;
  case Refus::lunette:case Refus::taille:return taille::oeilPiece(j.montage,j.verdict,emplacement,optionsRoue.mesure.crosseRentree);
  case Refus::piece:return j.montage.inconnue==piece?taille::rouge:taille::sans;
  default:return taille::sans;
 }
}
