// Pulse: a greeting when the title starts, then a log line every 30 seconds.
#include <VICEberg_mod.hpp>

static uint32_t pulse() {
    static bool first = true;
    if (first) {
        VICEberg::notify("Pulse  /  Running on the script thread");
        first = false;
    }
    VICEberg::log("[Pulse] tick");
    return 30000;
}

VICEberg_TICK(pulse)
