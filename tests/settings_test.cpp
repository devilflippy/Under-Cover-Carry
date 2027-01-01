// The settings file: today's template, the upgrade of an older file, and the page of Kerosene on a pretend menu.
// Only temporary files. No game installation or user settings required.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "menu_rows.hpp"
#include "touches.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
namespace fs=std::filesystem;
static std::string read(const fs::path& p){std::ifstream in(p,std::ios::binary);return {std::istreambuf_iterator<char>(in),{}};}
static void write(const fs::path& p,const std::string& t){std::ofstream(p,std::ios::binary)<<t;WritePrivateProfileStringA(nullptr,nullptr,nullptr,p.string().c_str());}
static std::string with(std::string t,const std::string& a,const std::string& b){const auto at=t.find(a);assert(at!=t.npos);return t.replace(at,a.size(),b);}
static fs::path g_dir;
static std::string g_ini;
static fs::path kModel="mods/UnderCoverCarry/UnderCoverCarry.default.ini";
static bool upgrade(const std::string& old){
    for(const auto& f:fs::directory_iterator(g_dir))fs::remove(f);
    write(g_ini,old);
    return settings::upgrade(g_ini.c_str(),fs::path(g_ini).wstring(),kModel.wstring(),L"test");
}
static std::string now(const char* s,const char* k){return settings::text(g_ini.c_str(),s,k);}
// ---- a pretend Kerosene
struct Item{char kind;KeroMenu menu;std::string label,text;float value,low,high;std::vector<std::string> options;void* fn;void* user;bool visible=true;};
static std::vector<Item> g_items;static std::vector<std::string> g_menus,g_notes;
static KeroItem put(Item i){g_items.push_back(i);return (KeroItem)g_items.size();}
static KeroseneApiV1 pretend(){
    KeroseneApiV1 a{};a.size=sizeof a;a.abi_major=KEROSENE_ADDON_ABI_MAJOR;
    a.menu_create=[](void*,const char* t)->KeroMenu{g_menus.push_back(t);return (KeroMenu)g_menus.size();};
    a.add_header=[](void*,KeroMenu m,const char* l){return put({'h',m,l});};
    a.add_link=[](void*,KeroMenu m,const char* l,const char*,KeroMenu){return put({'p',m,l});};
    a.add_toggle=[](void*,KeroMenu m,const char* l,const char*,int32_t v,KeroToggleFn f,void* u){return put({'t',m,l,"",(float)v,0,1,{},(void*)f,u});};
    a.add_int=[](void*,KeroMenu m,const char* l,const char*,int32_t v,int32_t lo,int32_t hi,int32_t,const char*,KeroIntFn f,void* u){return put({'i',m,l,"",(float)v,(float)lo,(float)hi,{},(void*)f,u});};
    a.add_float=[](void*,KeroMenu m,const char* l,const char*,float v,float lo,float hi,float,const char*,KeroFloatFn f,void* u){return put({'f',m,l,"",v,lo,hi,{},(void*)f,u});};
    a.add_list=[](void*,KeroMenu m,const char* l,const char*,const char* const* o,uint32_t n,int32_t v,KeroIntFn f,void* u){return put({'l',m,l,"",(float)v,0,(float)n-1,{o,o+n},(void*)f,u});};
    a.add_text_input=[](void*,KeroMenu m,const char* l,const char*,const char*,const char* v,KeroStringFn f,void* u){return put({'s',m,l,v,0,0,0,{},(void*)f,u});};
    a.item_set_visible=[](void*,KeroItem i,int32_t v)->int32_t{g_items.at(i-1).visible=v!=0;return 0;};
    a.item_set_text=[](void*,KeroItem i,const char* t)->int32_t{g_items.at(i-1).text=t;return 0;};
    a.item_set_int=[](void*,KeroItem i,int32_t v)->int32_t{g_items.at(i-1).value=(float)v;return 0;};
    a.notify=[](void*,const char* t){g_notes.push_back(t);};
    return a;
}
static Item& item(const char* menu,const char* label){for(Item& i:g_items)if(g_menus.at(i.menu-1)==menu&&i.label==label)return i;printf("missing %s / %s\n",menu,label);assert(false);abort();}
static void choose(Item& i,int v){((KeroIntFn)i.fn)(i.user,v);}
static void type(Item& i,const char* t){((KeroStringFn)i.fn)(i.user,t);}
static int g_changes=0;
static KeroseneApiV1 g_menu;
static void page(std::vector<kerosene::Row>(*rows)()){
    g_items.clear();g_menus.clear();g_notes.clear();g_menu=pretend();
    const kerosene::Host host{"test","Test","1",g_ini.c_str(),[](const std::string& t){return t;},rows,
        [](const char* s,const char*,const std::string& t){return touches::known(t,!strcmp(s,"Controller"));},[](const char*,const char*){++g_changes;}};
    assert(kerosene::start(&g_menu,host)==KEROSENE_OK);
    assert(g_menus.size()<=32);
}
// every setting is in the template with its default value, and every line of the template is a setting
static void template_matches(std::set<std::string> absent){
    const std::string model=kModel.string();
    std::set<std::string> seen;
    std::string section,line;std::ifstream in(kModel);
    while(std::getline(in,line)){
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        assert(std::all_of(line.begin(),line.end(),[](char c){return (unsigned char)c<128;}));
        if(!line.empty()&&line[0]=='['){assert(line.back()==']');section=line.substr(1,line.size()-2);continue;}
        if(line.empty()||line[0]==';')continue;
        const auto sign=line.find(" = ");assert(sign!=line.npos);
        const std::string key=line.substr(0,sign),value=line.substr(sign+3);
        const auto* e=settings::find(section.c_str(),key.c_str());
        if(!e){printf("unknown %s/%s\n",section.c_str(),key.c_str());assert(false);}
        if(strcmp(e->key,"*")&&value!=e->usual){printf("default of %s/%s\n",section.c_str(),key.c_str());assert(false);}
        assert(seen.insert(section+"/"+key).second);
    }
    for(const auto& e:settings::kEntries)if(strcmp(e.key,"*")&&!seen.count(std::string(e.section)+"/"+e.key)&&!absent.count(std::string(e.section)+"/"+e.key)){printf("not in the template: %s/%s\n",e.section,e.key);assert(false);}
}
static void rows_match(){
    for(const auto& r:menu::kRows){
        assert(strlen(r.label)<96&&strlen(r.help)<300&&!strstr(r.label," = ")&&!strstr(r.help," = "));
        if(!*r.section)continue;
        const auto* e=settings::find(r.section,r.key);
        if(!e){printf("row without setting %s/%s\n",r.section,r.key);assert(false);}
        float n;bool b;
        switch(r.kind){
        case kerosene::Kind::onoff:assert(settings::as_switch(e->usual,b));break;
        case kerosene::Kind::whole:case kerosene::Kind::real:assert(settings::as_number(e->usual,r.low,r.high,n));break;
        case kerosene::Kind::typed:assert(touches::known(e->usual,!strcmp(r.section,"Controller")));break;
        case kerosene::Kind::list:{bool found=false;for(auto& c:kerosene::split(r.choices,'|'))found|=c.starts_with(std::string(e->usual)+"=");assert(found);break;}
        default:assert(false);
        }
    }
}
static void temporary(){
    wchar_t t[MAX_PATH]{},d[MAX_PATH]{};GetTempPathW(MAX_PATH,d);assert(GetTempFileNameW(d,L"opt",0,t));
    fs::remove(t);fs::create_directory(t);g_dir=t;g_ini=(g_dir/"Test.ini").string();
}

int main(){
    temporary();
    template_matches({});
    rows_match();
    const std::string old=read("tests/reglages-1.1.0.ini"),model=read(kModel);
    // the published 1.1.0 file, untouched: the short list was its default, so the player gets the size limit
    assert(upgrade(old)&&read(g_ini)==model&&read(g_dir/"Test.before-test.ini")==old);
    assert(!settings::upgrade(g_ini.c_str(),fs::path(g_ini).wstring(),kModel.wstring(),L"test"));
    // a category added to the list: a choice, kept
    assert(upgrade(with(old,"FusilsAssaut = 0","FusilsAssaut = 1")));
    assert(now("Rules","GunLimit")=="list"&&now("GunList","AssaultRifles")=="1"&&now("GunList","SMGs")=="0");
    // the list turned off: any gun, as before
    assert(upgrade(with(old,"ArmesCourtes = 1","ArmesCourtes = 0"))&&now("Rules","GunLimit")=="none");
    // 1.0.2 had neither
    assert(upgrade(read("tests/reglages-1.0.2.ini"))&&now("Rules","GunLimit")=="size");
    // the trials of 1.2.0
    assert(upgrade("[Options.Concealment.Size]\nLimiteTaille=0\nMargeLargeur=4,5\n")&&now("Rules","GunLimit")=="none"&&now("SizeLimit","ExtraHeight")=="4,5");
    // the lists filled by hand, and other values
    const std::string mine=with(with(with(with(old,"[Weapons.Addons]","[Weapons.Addons]\n0x2234ABCD = sawnoff"),"[Clothing.Addons]","[Clothing.Addons]\n0x1234ABCD = jacket, regular"),"Dissimuler = B","Dissimuler = Espace"),"OeilBarre = 1","OeilBarre = 0");
    assert(upgrade(mine));
    char lines[200]{};GetPrivateProfileSectionA("Weapons.Addons",lines,sizeof lines,g_ini.c_str());assert(std::string(lines).starts_with("0x2234ABCD"));
    assert(read(g_ini).find("0x1234ABCD = jacket, regular")!=std::string::npos||read(g_ini).find("0x1234ABCD=jacket, regular")!=std::string::npos);
    assert(now("Keyboard","Conceal")=="Space"&&now("Display","ConcealmentEyes")=="0"&&now("Trunk","RecallAtTrunk")=="1");
    // the page: the page of the limit in use is the only one shown
    write(g_ini,model);
    page([]{return std::vector<kerosene::Row>(std::begin(menu::kRows),std::end(menu::kRows));});
    assert(item("Test","Size limit").visible&&!item("Test","Gun list").visible);
    choose(item("Test","Gun limit"),1);assert(now("Rules","GunLimit")=="list"&&!item("Test","Size limit").visible&&item("Test","Gun list").visible);
    choose(item("Test","Gun limit"),2);assert(now("Rules","GunLimit")=="none"&&!item("Test","Size limit").visible&&!item("Test","Gun list").visible);
    Item& margin=item("Size limit","Length, open jacket");((KeroFloatFn)margin.fn)(margin.user,4.5f);assert(now("SizeLimit","ExtraLengthOpen")=="4.50");
    type(item("Keyboard","Hide or take back"),"Banana");assert(now("Keyboard","Conceal")=="B"&&g_notes.size()==1);
    type(item("Controller","Hide or take back"),"DpadLeft");assert(now("Controller","Conceal")=="DpadLeft");
    assert(item("Test","Take guns back at the trunk").value==1); // after the sub-pages, on the first page again
    kerosene::stop();
    fs::remove_all(g_dir);puts("Settings OK");
}
