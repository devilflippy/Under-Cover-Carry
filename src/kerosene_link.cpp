// A link to the Kerosene page of the mod, for 6Mods. Kerosene only shows the modules of its own folder, mods, and 6Mods
// puts the mod in plugins. This small module goes next to Kerosene.asi and hands its calls to the mod. It holds no setting,
// draws nothing and runs nothing by itself. Without the mod, or with the mod already next to Kerosene, it does nothing.
// The same file is used by both mods; build.cmd gives MOD_MODULE, the file name of the mod.
#include <windows.h>
#include "kerosene_addon.h"

namespace {
FARPROC mod(const char* name) {
    const HMODULE m = GetModuleHandleW(MOD_MODULE); // asked each time: a reload of the plugins may move it
    return m ? GetProcAddress(m, name) : nullptr;
}
}
extern "C" KEROSENE_EXPORT int32_t KEROSENE_CALL kerosene_addon_info(KeroseneAddonInfoV1* out) {
    const auto f = reinterpret_cast<KeroseneAddonInfoFn>(mod("kerosene_addon_info"));
    return f ? f(out) : KEROSENE_ERROR; // refused by Kerosene, one line in its log
}
extern "C" KEROSENE_EXPORT int32_t KEROSENE_CALL kerosene_addon_init(const KeroseneApiV1* api) {
    const auto f = reinterpret_cast<KeroseneAddonInitFn>(mod("kerosene_addon_init"));
    return f ? f(api) : KEROSENE_ERROR;
}
extern "C" KEROSENE_EXPORT void KEROSENE_CALL kerosene_addon_shutdown(void) {
    if (const auto f = reinterpret_cast<KeroseneAddonShutdownFn>(mod("kerosene_addon_shutdown"))) f();
}
