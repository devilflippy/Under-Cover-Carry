#pragma once
#include <map>
#include <string>
#include <cstdio>
struct Words {
    std::map<std::string, std::string> words;      // la langue
    int speak(FILE* f) {
        words.clear();
        char line[1200];
        while (fgets(line, sizeof line, f)) {
            std::string s = line;
            if (s.compare(0, 3, "\xEF\xBB\xBF") == 0) s.erase(0, 3); // fichier enregistre par le Bloc-notes
            while (!s.empty() && (unsigned char)s.back() <= ' ') s.pop_back();
            const size_t at = s.find(" = ");
            if (s.empty() || s[0] == '#' || at == std::string::npos || at + 3 >= s.size()) continue;
            words[s.substr(0, at)] = s.substr(at + 3);
        }
        return (int)words.size();
    }
    std::string say(const std::string& english) const { const auto it = words.find(english); return it == words.end() ? english : it->second; }

};
