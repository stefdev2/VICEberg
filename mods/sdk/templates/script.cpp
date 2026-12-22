// @NAME@: a script on the title's script thread.
// To ship it with a name, an icon and a README, see Install in the SDK README (mods/sdk/README.md).
#include <ICEBERG_mod.hpp>

// The host starts this once the title runs. Porting a mod that has its own loop? Declare that
// function here instead (void ScriptMain();) and keep ICEBERG_SCRIPT below.
void ScriptMain() {
    ICEBERG::notify("@NAME@ loaded");
    do {
        // Your work for this frame. Natives are called from here, for example:
        //   uint64_t out[4];
        //   if (ICEBERG::invoke(ICEBERG::native("PLAYER::PLAYER_PED_ID"), {}, out)) { ... }
    } while (ICEBERG::wait(0));
}

ICEBERG_SCRIPT(ScriptMain)
