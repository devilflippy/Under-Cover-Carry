// The settings of the mod in the menu of Kerosene, under Addons. Kerosene finds the page by itself when this module is in the
// same folder; without Kerosene none of this runs. The settings file stays the only place where values are kept.
// Nothing runs each frame: only when the page is made and when the player changes a row.
// The same file is used by both mods; menu_rows.hpp holds what differs. Callbacks come on the game's script thread, like script().
#pragma once
#include <deque>
#include <string>
#include <vector>
#include "kerosene_addon.h"
#include "settings.hpp"

namespace kerosene {
enum class Kind {
    page,    // the rows after it go to a page of their own. choices: "Section/Key=value", shown only with that value
    back,    // the rows after it go to the first page again
    head,    // a heading
    onoff,   // 0 or 1
    list,    // choices: "value=Label|value=Label"
    whole,   // a number without decimals, from low to high
    real,    // a number with decimals
    typed,   // text, such as the keys of an action
};
struct Row {
    Kind kind;
    const char *section, *key;
    const char *label, *help;
    const char* choices = "";
    float low = 0, high = 1, step = 1;
    const char* format = "%d";
    const char* usual = nullptr; // when settings.hpp does not know the default value
};
// What the mod gives to the page.
struct Host {
    const char *id, *name, *version;
    const char* ini;
    std::string (*say)(const std::string&);                                  // a text in the player's language
    std::vector<Row> (*rows)();
    bool (*accepts)(const char* section, const char* key, const std::string&); // typed text that means something
    void (*changed)(const char* section, const char* key);                   // after the file was written
};
struct Live { Row row; std::vector<std::string> values; KeroItem item = 0; };
inline const KeroseneApiV1* g_api = nullptr;
inline Host g_host{};
inline std::deque<Live> g_live; // Kerosene keeps their addresses

inline std::string value_of(const Row& r) {
    std::string v = settings::text(g_host.ini, r.section, r.key);
    return v.empty() && r.usual ? r.usual : v;
}
inline bool wanted(const Row& r) { // the condition of a page
    const std::string c = r.choices;
    const size_t slash = c.find('/'), sign = c.find('=');
    if (slash == c.npos || sign == c.npos) return true;
    return !_stricmp(settings::text(g_host.ini, c.substr(0, slash).c_str(), c.substr(slash + 1, sign - slash - 1).c_str()).c_str(), c.c_str() + sign + 1);
}
inline std::vector<std::string> split(const std::string& s, char by) {
    std::vector<std::string> all;
    for (size_t at = 0; at <= s.size();) { const size_t end = (std::min)(s.find(by, at), s.size()); all.push_back(s.substr(at, end - at)); at = end + 1; }
    return all;
}
inline int index_of(const Live& l) {
    std::string v = value_of(l.row);
    for (int pass = 0; pass < 2; ++pass, v = settings::usual(l.row.section, l.row.key))
        for (size_t i = 0; i < l.values.size(); ++i) if (!_stricmp(l.values[i].c_str(), v.c_str())) return (int)i;
    return 0;
}
inline void keep(const Live& l, const std::string& value) {
    if (!settings::set(g_host.ini, l.row.section, l.row.key, value)) g_api->notify(g_api->context, g_host.say("The settings file could not be written").c_str());
    g_host.changed(l.row.section, l.row.key);
    for (const Live& other : g_live) if (other.row.kind == Kind::page && *other.row.choices) g_api->item_set_visible(g_api->context, other.item, wanted(other.row));
}
inline void KEROSENE_CALL on_whole(void* user, int32_t v) {
    const Live& l = *static_cast<const Live*>(user);
    if (l.row.kind != Kind::list) keep(l, std::to_string(v));
    else if (v >= 0 && v < (int)l.values.size()) keep(l, l.values[v]);
}
inline void KEROSENE_CALL on_real(void* user, float v) { char t[32]; snprintf(t, sizeof t, "%.2f", v); keep(*static_cast<const Live*>(user), t); }
inline void KEROSENE_CALL on_typed(void* user, const char* typed) {
    const Live& l = *static_cast<const Live*>(user);
    const std::string v = settings::trimmed(typed ? typed : "");
    if (v.empty() || !g_host.accepts(l.row.section, l.row.key, v)) {
        g_api->notify(g_api->context, g_host.say("Key not recognized. Nothing was changed.").c_str());
        g_api->item_set_text(g_api->context, l.item, value_of(l.row).c_str());
    } else keep(l, v);
}
// The mod changed this setting itself: the row follows.
inline void refresh(const char* section, const char* key) {
    if (g_api) for (const Live& l : g_live) if (l.row.kind == Kind::whole && !strcmp(l.row.section, section) && !strcmp(l.row.key, key))
        g_api->item_set_int(g_api->context, l.item, (int)settings::number(g_host.ini, section, key, l.row.low, l.row.high));
}
inline int32_t info(KeroseneAddonInfoV1* out, const Host& host) {
    out->abi_major = KEROSENE_ADDON_ABI_MAJOR;
    out->abi_minor = 1;
    snprintf(out->id, sizeof out->id, "%s", host.id);
    snprintf(out->name, sizeof out->name, "%s", host.name);
    snprintf(out->version, sizeof out->version, "%s", host.version);
    return KEROSENE_OK;
}
inline int32_t start(const KeroseneApiV1* api, const Host& host) {
    if (api->abi_major != KEROSENE_ADDON_ABI_MAJOR || !KEROSENE_API_HAS(api, item_set_text)) return KEROSENE_UNSUPPORTED_ABI;
    g_host = host; g_live.clear();
    void* const c = api->context;
    const KeroMenu first = api->menu_create(c, host.name); // the first page is the entry under Addons
    if (!first) return KEROSENE_ERROR;
    KeroMenu menu = first;
    for (const Row& r : host.rows()) {
        if (r.kind == Kind::back) { menu = first; continue; }
        const std::string label = host.say(r.label);
        if (r.kind == Kind::head) { api->add_header(c, menu, label.c_str()); continue; }
        const std::string help = *r.help ? host.say(r.help) : std::string();
        Live& l = g_live.emplace_back(Live{r});
        switch (r.kind) {
        case Kind::page:
            menu = api->menu_create(c, label.c_str());
            l.item = api->add_link(c, first, label.c_str(), help.c_str(), menu);
            if (!wanted(r)) api->item_set_visible(c, l.item, 0);
            break;
        case Kind::onoff: {
            bool on = false;
            if (!settings::as_switch(value_of(r), on)) settings::as_switch(settings::usual(r.section, r.key), on);
            l.item = api->add_toggle(c, menu, label.c_str(), help.c_str(), on, on_whole, &l);
            break; }
        case Kind::list: {
            std::vector<std::string> names;
            for (const std::string& choice : split(r.choices, '|')) {
                const size_t sign = choice.find('=');
                l.values.push_back(choice.substr(0, sign));
                names.push_back(host.say(choice.substr(sign + 1)));
            }
            std::vector<const char*> shown;
            for (const std::string& n : names) shown.push_back(n.c_str());
            l.item = api->add_list(c, menu, label.c_str(), help.c_str(), shown.data(), (uint32_t)shown.size(), index_of(l), on_whole, &l);
            break; }
        case Kind::whole:
            l.item = api->add_int(c, menu, label.c_str(), help.c_str(), (int)settings::number(host.ini, r.section, r.key, r.low, r.high), (int)r.low, (int)r.high, (int)r.step, r.format, on_whole, &l);
            break;
        case Kind::real:
            l.item = api->add_float(c, menu, label.c_str(), help.c_str(), settings::number(host.ini, r.section, r.key, r.low, r.high), r.low, r.high, r.step, r.format, on_real, &l);
            break;
        case Kind::typed:
            l.item = api->add_text_input(c, menu, label.c_str(), help.c_str(), nullptr, value_of(r).c_str(), on_typed, &l);
            break;
        default: break;
        }
    }
    g_api = api;
    return KEROSENE_OK;
}
inline void stop() { g_api = nullptr; g_live.clear(); }
constexpr const char* kLanguages = "auto=Same as the game|en=English|fr=Français|de=Deutsch|it=Italiano|es=Español (España)|es-mx=Español (Latinoamérica)|pt-br=Português (Brasil)|"
    "pl=Polski|ru=Русский|ja=日本語|ko=한국어|zh-cn=简体中文|zh-tw=繁體中文";
} // namespace kerosene
