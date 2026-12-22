// Hola: a greeting, then a banner at the top right for 300 frames, from a script.
#include <VICEberg_mod.hpp>

static void hola() {
    VICEberg::log("Hola started on the script thread");
    VICEberg::notify("Hello from a native VICEberg mod");
    for (int frame = 0; frame < 300; ++frame) {
        VICEberg::rect(.725f, .035f, .25f, .052f, 0x19122CEB);
        VICEberg::rect(.725f, .035f, .002f, .052f, 0xFF5CB1FF);
        VICEberg::text("VICEberg   /   Example mod", .85f, .047f, .02f, 0xFFFAFFFF, 1);
        if (!VICEberg::wait(0))
            return;
    }
}

VICEberg_SCRIPT(hola)
