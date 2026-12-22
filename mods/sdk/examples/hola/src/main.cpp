// Hola: a greeting, then a banner at the top right for 300 frames, from a script.
#include <ICEBERG_mod.hpp>

static void hola() {
    ICEBERG::log("Hola started on the script thread");
    ICEBERG::notify("Hello from a native ICEBERG mod");
    for (int frame = 0; frame < 300; ++frame) {
        ICEBERG::rect(.725f, .035f, .25f, .052f, 0x19122CEB);
        ICEBERG::rect(.725f, .035f, .002f, .052f, 0xFF5CB1FF);
        ICEBERG::text("ICEBERG   /   Example mod", .85f, .047f, .02f, 0xFFFAFFFF, 1);
        if (!ICEBERG::wait(0))
            return;
    }
}

ICEBERG_SCRIPT(hola)
