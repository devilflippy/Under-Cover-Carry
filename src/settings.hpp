// The settings file, read and written in one place. options_table.hpp lists every setting with its default value and the
// names it had in older versions (they were in French up to Quick Mount Wheel 1.0.3 and Under Cover Carry 1.1.0).
// The same file is used by both mods. Reading tries the current name, then the older ones, then the default.
#pragma once
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace settings {
struct Entry {
    const char *section, *key; // key "*": any key of the section, kept as it is
    const char* usual;         // the default value, as in the settings template
    const char* old;           // "Section/Key|Section/Key", the older places, newest first
};
// What a value must look like for the file to be believed; anything else gives the default.
inline std::string trimmed(std::string s) { // without the comment some people add after a value
    if (const size_t at = s.find(';'); at != s.npos) s.erase(at);
    while (!s.empty() && (unsigned char)s.back() <= ' ') s.pop_back();
    size_t n = 0;
    while (n < s.size() && (unsigned char)s[n] <= ' ') ++n;
    return s.substr(n);
}
inline std::string raw(const char* ini, const std::string& section, const std::string& key) {
    char t[160]{};
    GetPrivateProfileStringA(section.c_str(), key.c_str(), "", t, sizeof t, ini);
    return trimmed(t);
}
// The French words older files could hold, one by one: "Ctrl, Echap" gives "Ctrl, Esc".
inline std::string modern(const std::string& value) {
    constexpr const char* kWords[][2] = {{"Aucune", "None"}, {"Espace", "Space"}, {"Echap", "Esc"}, {"Entree", "Enter"}, {"Retour", "Backspace"},
        {"Haut", "Up"}, {"Bas", "Down"}, {"Gauche", "Left"}, {"Droite", "Right"}, {"MoletteHaut", "WheelUp"}, {"MoletteBas", "WheelDown"},
        {"Maj", "Shift"}, {"Verrmaj", "CapsLock"}, {"Suppr", "Delete"}, {"Inser", "Insert"}, {"armurerie", "shop"}, {"terrain", "field"}};
    std::string out;
    for (size_t i = 0; i < value.size();) {
        const size_t end = (std::min)(value.find_first_of(", \t", i), value.size());
        std::string word = value.substr(i, end - i);
        for (const auto& w : kWords) if (!_stricmp(w[0], word.c_str())) word = w[1];
        out += word;
        for (i = end; i < value.size() && strchr(", \t", value[i]); ++i) out += value[i];
    }
    return out;
}
// The value an older file gives to this setting, in today's words. Empty: none.
inline std::string older(const char* ini, const Entry& e, const char* key) {
    for (const char* p = e.old; *p;) {
        const char* slash = strchr(p, '/');
        const char* end = strchr(p, '|');
        if (!end) end = p + strlen(p);
        if (!slash || slash > end) break;
        std::string name(slash + 1, end);
        if (name == "*") name = key;
        if (const std::string v = raw(ini, std::string(p, slash), name); !v.empty()) return modern(v);
        p = *end ? end + 1 : end;
    }
    return {};
}
} // namespace settings

#include "options_table.hpp" // kEntries, kLists and inherited(), which differ between the mods

namespace settings {
inline const Entry* find(const char* section, const char* key) {
    for (const Entry& e : kEntries) if (!strcmp(e.section, section) && (!strcmp(e.key, key) || !strcmp(e.key, "*"))) return &e;
    return nullptr;
}
inline std::string usual(const char* section, const char* key) { const Entry* e = find(section, key); return e ? e->usual : ""; }
inline std::string text(const char* ini, const char* section, const char* key) {
    if (std::string v = raw(ini, section, key); !v.empty()) return v;
    const Entry* e = find(section, key);
    if (!e) return {};
    const std::string v = inherited(ini, *e, key);
    return v.empty() ? e->usual : v;
}
inline bool as_switch(const std::string& v, bool& out) {
    char* end{}; const long n = strtol(v.c_str(), &end, 10);
    if (v.empty() || *end || (n != 0 && n != 1)) return false;
    out = n == 1; return true;
}
inline bool as_number(std::string v, float low, float high, float& out) { // a comma is read as a point
    for (char& c : v) if (c == ',') c = '.';
    char* end{}; const float n = strtof(v.c_str(), &end);
    if (v.empty() || *end || !(n >= low && n <= high)) return false;
    out = n; return true;
}
inline bool flag(const char* ini, const char* section, const char* key) {
    bool on = false;
    if (!as_switch(text(ini, section, key), on)) as_switch(usual(section, key), on);
    return on;
}
inline float number(const char* ini, const char* section, const char* key, float low, float high) {
    float n = 0;
    if (!as_number(text(ini, section, key), low, high, n)) as_number(usual(section, key), low, high, n);
    return n;
}
inline bool set(const char* ini, const char* section, const char* key, const std::string& value) {
    return *ini && WritePrivateProfileStringA(section, key, value.c_str(), ini);
}
// [General] only exists in today's files.
inline bool outdated(const char* ini) {
    char t[8]{};
    return GetFileAttributesA(ini) != INVALID_FILE_ATTRIBUTES && !GetPrivateProfileSectionA("General", t, sizeof t, ini);
}
// A file of an older version becomes a copy of the template, comments included, with the values of the player. The old one
// stays beside it under another name. Nothing is lost if a step fails: the old file remains and its names are still read.
inline bool upgrade(const char* ini, const std::wstring& path, const std::wstring& model, const wchar_t* version) {
    if (!outdated(ini)) return false;
    FILE* f = _wfopen(model.c_str(), L"rb");
    if (!f) return false;
    std::string whole; char part[4096];
    for (size_t n; (n = fread(part, 1, sizeof part, f)) != 0;) whole.append(part, n);
    fclose(f);
    if (whole.find("[General]") == whole.npos) return false; // not today's template
    std::string out, section;
    for (size_t i = 0; i < whole.size();) {
        const size_t end = (std::min)(whole.find('\n', i), whole.size());
        std::string line = whole.substr(i, end - i);
        i = end + 1;
        const bool cr = !line.empty() && line.back() == '\r';
        if (cr) line.pop_back();
        const char* const eol = cr ? "\r\n" : "\n";
        if (!line.empty() && line[0] == '[') {
            section = line.substr(1, line.find(']') - 1);
            out += line + eol;
            for (const char* list : kLists) if (section == list) { // the player's own lines, kept as they are
                std::string lines(32767, '\0');
                const DWORD n = GetPrivateProfileSectionA(list, lines.data(), (DWORD)lines.size(), ini);
                if (n >= lines.size() - 2) return false; // longer than Windows reads: leave the file alone
                for (const char* s = lines.c_str(); *s; s += strlen(s) + 1) out += std::string(s) + eol;
            }
            continue;
        }
        const size_t sign = line.find('=');
        if (!line.empty() && line[0] != ';' && sign != line.npos) {
            const std::string key = trimmed(line.substr(0, sign));
            if (const Entry* e = find(section.c_str(), key.c_str()))
                if (const std::string v = inherited(ini, *e, key.c_str()); !v.empty()) line = key + " = " + v;
        }
        out += line + eol;
    }
    const std::wstring stem = path.substr(0, path.find_last_of(L'.'));
    std::wstring kept = stem + L".before-" + version + L".ini";
    for (int i = 2; !CopyFileW(path.c_str(), kept.c_str(), TRUE); ++i) {
        if (GetLastError() != ERROR_FILE_EXISTS || i > 9) return false;
        kept = stem + L".before-" + version + L"-" + std::to_wstring(i) + L".ini";
    }
    const std::wstring fresh = stem + L".new";
    f = _wfopen(fresh.c_str(), L"wb");
    if (!f) return false;
    const bool written = fwrite(out.data(), 1, out.size(), f) == out.size();
    if ((fclose(f) != 0) | !written || !MoveFileExW(fresh.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) { DeleteFileW(fresh.c_str()); return false; }
    WritePrivateProfileStringA(nullptr, nullptr, nullptr, ini); // forget what Windows remembers of the old file
    return true;
}
} // namespace settings
