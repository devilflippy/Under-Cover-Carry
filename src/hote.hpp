#pragma once
#include <windows.h>
#include <string>

// Detect the provider by its exports, even if vise_core is also present.
// Both hosts load the ASI after their API is available. Never load a second DLL.
namespace hote {
enum class Provider { missing, standalone, bridge };
template<class Has> Provider identify(Has has) {
    if (!has("scriptRegister") || !has("nativeCall")) return Provider::missing;
    return has("vise_compat_vicehook_init") ? Provider::bridge : Provider::standalone;
}
// A launcher may already have loaded another installation's DLL of the
// same name. Prefer the actual host beside the ASI or at its VISE root.
template<class Lookup> HMODULE choose(std::wstring path, Lookup lookup) {
    constexpr auto dll = L"ViceHook.dll";
    const auto sep = path.find_last_of(L"\\/");
    if (sep != std::wstring::npos) {
        path.resize(sep + 1);
        const auto parent = sep ? path.find_last_of(L"\\/", sep - 1) : std::wstring::npos;
        const bool plugins = parent != std::wstring::npos &&
            _wcsicmp(path.substr(parent + 1, sep - parent - 1).c_str(), L"plugins") == 0;
        if (plugins) {
            if (auto h = lookup((path.substr(0, parent + 1) + dll).c_str())) return h;
        }
        if (auto h = lookup((path + dll).c_str())) return h;
    }
    return lookup(dll);
}
struct Api {
    explicit Api(const wchar_t* path) : module(choose(path, GetModuleHandleW)) {}
    HMODULE module;
    Provider provider = identify([this](const char* key) {
        return module && GetProcAddress(module,key);
    });
    template<class T> bool operator()(T& out, const char* key) const {
        out = provider == Provider::missing ? nullptr :
            reinterpret_cast<T>(reinterpret_cast<void*>(GetProcAddress(module,key)));
        return out != nullptr;
    }
    const char* name() const {
        return provider == Provider::bridge ? "VISE bridge" :
               provider == Provider::standalone ? "standalone" : "missing or incomplete";
    }
};
inline float (*basicWidth)(const char*,float);
inline float approximate(const char* s,float size,int) { return basicWidth(s,size)*.74f; }
template<class Resolve, class Width> bool bindWidth(const Resolve& resolve, Width& width) {
    if (resolve(width,"getTextWidthFont")) return true;
    if (!resolve(basicWidth,"getTextWidth")) return false;
    width = approximate;
    return true;
}
}
