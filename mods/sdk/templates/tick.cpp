// @NAME@: a function the host calls on the title's script thread.
// To ship it with a name, an icon and a README, see Install in the SDK README (mods/sdk/README.md).
#include <VICEberg_mod.hpp>

// Called on the first frame, then again once the milliseconds it returns have passed
// (0: every frame). Return promptly: the title waits for it.
static uint32_t update() {
    static bool first = true;
    if (first) {
        VICEberg::notify("@NAME@ loaded");
        first = false;
    }
    return 250;
}

VICEberg_TICK(update)
