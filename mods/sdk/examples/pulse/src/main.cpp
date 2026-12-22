// Pulse: a greeting when the title starts, then a log line every 30 seconds.
#include <ICEBERG_mod.hpp>

static uint32_t pulse() {
    static bool first = true;
    if (first) {
        ICEBERG::notify("Pulse  /  Running on the script thread");
        first = false;
    }
    ICEBERG::log("[Pulse] tick");
    return 30000;
}

ICEBERG_TICK(pulse)
