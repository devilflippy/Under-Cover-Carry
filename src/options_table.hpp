// Every setting of Under Cover Carry: where it is, its default value, and its names up to 1.1.0. Included by settings.hpp.
#pragma once
namespace settings {
inline constexpr Entry kEntries[] = {
    {"General", "Concealment", "1", "Options.Concealment/Dissimulation|Options/Dissimulation"},
    {"General", "Language", "auto", "Langue/Langue"},
    {"Rules", "OneGunOnly", "1", "Options.Concealment.Restrictions/UneSeuleArme|Options/UneSeuleArme"},
    {"Rules", "OuterwearRequired", "1", "Options.Concealment.Restrictions/VetementRequis|Options/VetementRequis"},
    {"Rules", "AddedClothes", "jackets", ""},
    {"Rules", "GunLimit", "size", ""}, // see inherited()
    {"SizeLimit", "SameSizesForBoth", "1", "Options.Concealment.Size/Equite"},
    {"SizeLimit", "ShortJackets", "1", "Options.Concealment.Size/VestesCourtes"},
    {"SizeLimit", "FoldStocks", "1", "Options.Concealment.Size/CrosseRentree"},
    {"SizeLimit", "ExtraLengthOpen", "3", "Options.Concealment.Size/MargeLongueurOuvert"},
    {"SizeLimit", "ExtraLengthClosed", "4", "Options.Concealment.Size/MargeLongueurFerme"},
    {"SizeLimit", "ExtraHeight", "3", "Options.Concealment.Size/MargeLargeur"},
    {"SizeLimit", "Forgiving", "0", "Options.Concealment.Size/Souple"},
    {"SizeLimit", "ForgivingOpenPercent", "10", "Options.Concealment.Size/SoupleOuvertPourcent"},
    {"SizeLimit", "ForgivingClosedPercent", "15", "Options.Concealment.Size/SoupleFermePourcent"},
    {"SizeLimit", "ForgivingExtra", "2", "Options.Concealment.Size/SoupleCm"},
    {"GunList", "SMGs", "0", "Weapons.Categories/Mitraillettes"},
    {"GunList", "Shotguns", "0", "Weapons.Categories/FusilsAPompe"},
    {"GunList", "AssaultRifles", "0", "Weapons.Categories/FusilsAssaut"},
    {"GunList", "Rifles", "0", "Weapons.Categories/Fusils"},
    {"GunList", "SniperRifles", "0", "Weapons.Categories/FusilsPrecision"},
    {"GunList", "MachineGuns", "0", "Weapons.Categories/Mitrailleuses"},
    {"GunList", "Launchers", "0", "Weapons.Categories/Lanceurs"},
    {"GunList", "SpecialWeapons", "0", "Weapons.Categories/ArmesSpeciales"},
    {"GunList", "OtherWeapons", "0", "Weapons.Categories/Autres"},
    {"Trunk", "RecallAtTrunk", "1", "Options.Concealment.Trunk/RappelCoffre|Options/RappelCoffre"},
    {"Trunk", "EarlyRecall", "1", "Options.Concealment.Trunk/RappelAnticipeCoffre|Options/RappelAnticipeCoffre"},
    {"Display", "ButtonHint", "1", "Options.Concealment.Indicators/RaccourcisDissimulation|Options/RaccourcisDissimulation"},
    {"Display", "ConcealmentEyes", "1", "Options.Concealment.Indicators/OeilBarre|Options/OeilBarre"},
    {"Keyboard", "OpenWheel", "Tab", "Touches/Tenir"},
    {"Keyboard", "Conceal", "B", "Touches/Dissimuler"},
    {"Controller", "Enabled", "1", "Options.Controls.Controller/Active|Manette/Active"},
    {"Controller", "ButtonSymbols", "auto", "Manette/Symboles"},
    {"Controller", "OpenWheel", "LB", "Manette/Tenir"},
    {"Controller", "Conceal", "DpadDown", "Manette/Dissimuler"},
    {"Advanced", "LimitWheelTo60FPS", "0", "Options.Display.FramePacing/LimiteRoue60|Options/LimiteRoue60"},
};
// Lists the player fills by hand for other mods: same names as before, lines kept as they are.
inline constexpr const char* kLists[] = {"Weapons.Exceptions", "Weapons.Addons", "Clothing.Addons"};

// GunLimit replaces ArmesCourtes (1.1.0) and LimiteTaille (1.2.0 trials). 1.1.0 came with ArmesCourtes = 1, so that value
// alone is not a choice: such a file gets the size limit, unless the player added a category to the list. ArmesCourtes = 0
// is a choice: any gun, as before.
inline std::string inherited(const char* ini, const Entry& e, const char* key) {
    if (strcmp(key, "GunLimit")) return older(ini, e, key);
    const auto is = [ini](const char* place, char value) {
        const std::string v = older(ini, {"", "", "", place}, "");
        return v.size() == 1 && v[0] == value;
    };
    constexpr const char* kShort = "Options.Concealment.Restrictions/ArmesCourtes|Options/ArmesCourtes";
    constexpr const char* kSize = "Options.Concealment.Size/LimiteTaille";
    if (is(kShort, '1')) {
        for (const Entry& c : kEntries) if (!strcmp(c.section, "GunList") && is(c.old, '1')) return "list";
        return "size";
    }
    if (is(kSize, '1')) return "size";
    return is(kSize, '0') || is(kShort, '0') ? "none" : "";
}
} // namespace settings
