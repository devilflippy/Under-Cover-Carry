// Temporary test profiles. No game installation, loader or user settings required.
#include "modfiles.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <cstdio>
namespace fs=std::filesystem;
static void put(const fs::path& path,const char* text) {
    fs::create_directories(path.parent_path());
    std::ofstream out(path);
    out<<text;
    assert(out.good());
}
static std::string get(const fs::path& path) {
    std::ifstream in(path);
    std::string text;
    in>>text;
    return text;
}
static void check(const fs::path& host,const std::wstring& name) {
    fs::create_directories(host);
    const auto root=host/name;
    const auto module=host/(name+L".asi");
    const auto legacy=host/(name+L".ini");
    const auto ini=root/(name+L".ini");
    const auto seed=root/(name+L".default.ini");
    modfiles::Files f;
    f.init(module.wstring());
    assert(fs::is_directory(root));
    put(seed,"factory");
    assert(f.config()==ini.wstring() && get(ini)=="factory");
    put(ini,"custom");
    put(seed,"new");
    put(legacy,"old");
    assert(get(f.config())=="custom" && get(legacy)=="old");
    fs::remove(ini);
    assert(f.config()==ini.wstring() && get(ini)=="old" && get(legacy)=="old");
    const auto lang=name+L".fr.txt";
    put(host/lang,"legacy");
    assert(get(f.language("fr"))=="legacy");
    put(root/L"Languages"/lang,"current");
    assert(get(f.language("fr"))=="current");
    if (name==L"QuickMountWheel") {
        const auto presets=name+L".memoire.txt";
        put(host/presets,"preset");
        assert(f.presets()==(root/presets).wstring() && get(root/presets)=="preset");
        put(root/presets,"edited");
        assert(get(f.presets())=="edited" && get(host/presets)=="preset");
        put(host/L"QuickMountWheel.txt","old");
        assert(get(f.table())=="old");
        put(root/L"Data"/L"QuickMountWheel.txt","new");
        assert(get(f.table())=="new");
        for (auto relative : {L"jeu-02.png",L"states\\iron-fitted.png"}) {
            const auto leaf=std::wstring(L"\\")+relative;
            put(root/relative,"old");
            assert(get(modfiles::icon(f.oldBase,leaf))=="old");
            put(root/L"Icons"/relative,"new");
            assert(get(modfiles::icon(f.oldBase,leaf))=="new");
        }
    }
}
int main() {
    _set_error_mode(_OUT_TO_STDERR);
    wchar_t file[MAX_PATH]{};
    const auto scratch=fs::temp_directory_path();
    assert(GetTempFileNameW(scratch.c_str(),L"qmw",0,file));
    const fs::path root=file;
    assert(fs::remove(root) && fs::create_directory(root));
    for(auto host:{L"mods",L"plugins"})for(auto name:{L"QuickMountWheel",L"UnderCoverCarry"})
        check(root/L"Profil de test été"/host,name);
    assert(root.parent_path()==scratch.lexically_normal() || fs::equivalent(root.parent_path(),scratch));
    fs::remove_all(root);
    puts("Layout OK: clean, legacy, mixed, custom INIs, presets, languages, table and icons on both hosts");
}
