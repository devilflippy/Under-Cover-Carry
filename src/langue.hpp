// UnderCoverCarry : la langue de la page. UnderCoverCarry.ini, [General] Language : « auto » suit le jeu, sinon le code d'un fichier UnderCoverCarry.<code>.txt.
// Un fichier absent, ou un texte absent du fichier : l'anglais.
#pragma once
#include <windows.h>
#include <string>
#include <vector>

namespace langue {
constexpr uint64_t kGame = 0x397CA033246E825A; // GET_CURRENT_LANGUAGE
// Le jeu rend l'empreinte (joaat) du code de sa langue, pas un numero : « fr » releve en jeu le 26/12 (AA176149).
constexpr uint32_t joaat(const char* t) {
    uint32_t h = 0;
    for (; *t; ++t) { h += (unsigned char)*t; h += h << 10; h ^= h >> 6; }
    h += h << 3; h ^= h >> 11; return h + (h << 15);
}
static_assert(joaat("fr") == 0xAA176149);
// les codes du jeu, et quelques autres ecritures possibles des memes langues
constexpr const char* kGameCodes[][2] = {{"en-us", "en"}, {"en", "en"}, {"fr", "fr"}, {"de", "de"}, {"it", "it"}, {"jp", "ja"}, {"ja", "ja"}, {"ko", "ko"}, {"kr", "ko"}, {"pl", "pl"}, {"pt", "pt"},
    {"br", "pt-br"}, {"pt-br", "pt-br"}, {"ru", "ru"}, {"es", "es"}, {"mx", "es-mx"}, {"es-mx", "es-mx"}, {"zh-cn", "zh-cn"}, {"cn", "zh-cn"}, {"zh", "zh-cn"}, {"zh-tw", "zh-tw"}, {"tw", "zh-tw"}};
inline std::string of_windows(LANGID id) {
    const int sub = SUBLANGID(id);
    switch (PRIMARYLANGID(id)) {
    case LANG_FRENCH: return "fr"; case LANG_GERMAN: return "de"; case LANG_ITALIAN: return "it"; case LANG_JAPANESE: return "ja";
    case LANG_KOREAN: return "ko"; case LANG_POLISH: return "pl"; case LANG_RUSSIAN: return "ru";
    case LANG_PORTUGUESE: return sub == SUBLANG_PORTUGUESE_BRAZILIAN ? "pt-br" : "pt";
    case LANG_SPANISH: return sub == SUBLANG_SPANISH_MEXICAN ? "es-mx" : "es";
    case LANG_CHINESE: return sub == SUBLANG_CHINESE_TRADITIONAL || sub == SUBLANG_CHINESE_HONGKONG ? "zh-tw" : "zh-cn";
    }
    return "en";
}
inline std::string base(const std::string& code) { return code.substr(0, code.find('-')); }
inline std::string of_game(uint32_t hash, const std::string& windows) { // inconnue : la langue de Windows
    for (const auto& c : kGameCodes) if (joaat(c[0]) == hash) return c[1];
    return windows;
}
// les fichiers a essayer, dans l'ordre : pt-br puis pt, zh-tw puis zh-cn...
inline std::vector<std::string> files(const std::string& code) {
    std::vector<std::string> all{code};
    const std::string b = base(code);
    for (const std::string& s : {b, b + "-br", b + "-cn"}) if ((s == b || (b == "pt" && s == "pt-br") || (b == "zh" && s == "zh-cn")) && s != code) all.push_back(s);
    return all;
}
inline bool plain(const std::string& code) { // un code, jamais un chemin
    for (const char c : code) if (!isalnum((unsigned char)c) && c != '-') return false;
    return !code.empty() && code.size() < 12;
}
// La police etroite n'a ni chinois, ni japonais, ni coreen : ces langues prennent celle du menu
inline bool wide(const std::string& code) { const std::string b = base(code); return b == "zh" || b == "ja" || b == "ko"; }
} // namespace langue
