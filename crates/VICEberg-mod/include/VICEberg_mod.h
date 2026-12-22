/*
 * VICEberg Native Linux Mod ABI v1 (C11 / C++11 compatible)
 *
 * Export `VICEberg_mod_entry` with signature `VICEberg_mod_entry_fn`:
 *
 *     bool VICEberg_mod_entry(const VICEberg_host_api_t *host,
 *                            VICEberg_mod_callbacks_t *callbacks);
 *
 * Check `host->abi_version == VICEberg_MOD_ABI_VERSION` and
 * `host->size >= sizeof(VICEberg_host_api_t)`, or to also run on an older host,
 * `host->size >= offsetof(VICEberg_host_api_t, <the first field not needed>)`. Never unwind or throw C++
 * exceptions across any callback boundary.
 */

#ifndef VICEberg_MOD_H
#define VICEberg_MOD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VICEberg_MOD_ABI_VERSION 1u
/* Newest minor ABI version this header describes (1.4); a mod names the one it needs as
 * `abi = "1.4"` in mod.toml, and a host refuses one newer than its own. */
#define VICEberg_MOD_ABI_MINOR 4u
#define VICEberg_MOD_ENTRY_SYMBOL "VICEberg_mod_entry"

/* Borrowed UTF-8 byte view (no trailing NUL required). */
typedef struct VICEberg_utf8 {
    const uint8_t *data;
    size_t len;
} VICEberg_utf8_t;

#ifdef __cplusplus
#define VICEberg_UTF8_LIT(literal) \
    VICEberg_utf8_t{ reinterpret_cast<const uint8_t *>(literal), sizeof(literal) - 1u }
#else
#define VICEberg_UTF8_LIT(literal) \
    ((VICEberg_utf8_t){ (const uint8_t *)(literal), sizeof(literal) - 1u })
#endif

/* Logging severity levels. */
typedef uint8_t VICEberg_log_level_t;
#define VICEberg_LOG_ERROR ((VICEberg_log_level_t)0u)
#define VICEberg_LOG_WARN  ((VICEberg_log_level_t)1u)
#define VICEberg_LOG_INFO  ((VICEberg_log_level_t)2u)
#define VICEberg_LOG_DEBUG ((VICEberg_log_level_t)3u)

/* Input block bitmasks (1-frame auto-lapsing). */
#define VICEberg_BLOCK_KEYBOARD (1u << 0)
#define VICEberg_BLOCK_PAD_NAV  (1u << 1)
#define VICEberg_BLOCK_ALL_PAD  (1u << 2)
#define VICEberg_BLOCK_MOUSE    (1u << 3)

/* Modifier flags for key chords and on_key callbacks. */
#define VICEberg_MOD_CTRL  ((uint8_t)(1u << 0))
#define VICEberg_MOD_SHIFT ((uint8_t)(1u << 1))
#define VICEberg_MOD_ALT   ((uint8_t)(1u << 2))

/* GameInput-compatible gamepad button bitmasks. */
#define VICEberg_PAD_MENU           (1u << 0)
#define VICEberg_PAD_VIEW           (1u << 1)
#define VICEberg_PAD_A              (1u << 2)
#define VICEberg_PAD_B              (1u << 3)
#define VICEberg_PAD_X              (1u << 4)
#define VICEberg_PAD_Y              (1u << 5)
#define VICEberg_PAD_DPAD_UP        (1u << 6)
#define VICEberg_PAD_DPAD_DOWN      (1u << 7)
#define VICEberg_PAD_DPAD_LEFT      (1u << 8)
#define VICEberg_PAD_DPAD_RIGHT     (1u << 9)
#define VICEberg_PAD_LEFT_SHOULDER  (1u << 10)
#define VICEberg_PAD_RIGHT_SHOULDER (1u << 11)
#define VICEberg_PAD_LEFT_THUMB     (1u << 12)
#define VICEberg_PAD_RIGHT_THUMB    (1u << 13)
#define VICEberg_PAD_NAV_MASK \
    (VICEberg_PAD_A | VICEberg_PAD_B | VICEberg_PAD_DPAD_UP | VICEberg_PAD_DPAD_DOWN | \
     VICEberg_PAD_DPAD_LEFT | VICEberg_PAD_DPAD_RIGHT)
#define VICEberg_PAD_ALL_BUTTONS 0x3FFFu

/* Controller vendor glyph families. */
typedef uint8_t VICEberg_pad_vendor_t;
#define VICEberg_PAD_VENDOR_GENERIC     ((VICEberg_pad_vendor_t)0u)
#define VICEberg_PAD_VENDOR_XBOX        ((VICEberg_pad_vendor_t)1u)
#define VICEberg_PAD_VENDOR_PLAYSTATION ((VICEberg_pad_vendor_t)2u)
#define VICEberg_PAD_VENDOR_SWITCH      ((VICEberg_pad_vendor_t)3u)

/* Standard Windows virtual-key codes (winuser.h). */
#define VICEberg_VK_BACK       ((uint8_t)0x08u)
#define VICEberg_VK_TAB        ((uint8_t)0x09u)
#define VICEberg_VK_RETURN     ((uint8_t)0x0Du)
#define VICEberg_VK_SHIFT      ((uint8_t)0x10u)
#define VICEberg_VK_CONTROL    ((uint8_t)0x11u)
#define VICEberg_VK_MENU       ((uint8_t)0x12u)
#define VICEberg_VK_PAUSE      ((uint8_t)0x13u)
#define VICEberg_VK_CAPITAL    ((uint8_t)0x14u)
#define VICEberg_VK_ESCAPE     ((uint8_t)0x1Bu)
#define VICEberg_VK_SPACE      ((uint8_t)0x20u)
#define VICEberg_VK_PRIOR      ((uint8_t)0x21u)
#define VICEberg_VK_NEXT       ((uint8_t)0x22u)
#define VICEberg_VK_END        ((uint8_t)0x23u)
#define VICEberg_VK_HOME       ((uint8_t)0x24u)
#define VICEberg_VK_LEFT       ((uint8_t)0x25u)
#define VICEberg_VK_UP         ((uint8_t)0x26u)
#define VICEberg_VK_RIGHT      ((uint8_t)0x27u)
#define VICEberg_VK_DOWN       ((uint8_t)0x28u)
#define VICEberg_VK_INSERT     ((uint8_t)0x2Du)
#define VICEberg_VK_DELETE     ((uint8_t)0x2Eu)

#define VICEberg_VK_0          ((uint8_t)0x30u)
#define VICEberg_VK_1          ((uint8_t)0x31u)
#define VICEberg_VK_2          ((uint8_t)0x32u)
#define VICEberg_VK_3          ((uint8_t)0x33u)
#define VICEberg_VK_4          ((uint8_t)0x34u)
#define VICEberg_VK_5          ((uint8_t)0x35u)
#define VICEberg_VK_6          ((uint8_t)0x36u)
#define VICEberg_VK_7          ((uint8_t)0x37u)
#define VICEberg_VK_8          ((uint8_t)0x38u)
#define VICEberg_VK_9          ((uint8_t)0x39u)

#define VICEberg_VK_A          ((uint8_t)0x41u)
#define VICEberg_VK_B          ((uint8_t)0x42u)
#define VICEberg_VK_C          ((uint8_t)0x43u)
#define VICEberg_VK_D          ((uint8_t)0x44u)
#define VICEberg_VK_E          ((uint8_t)0x45u)
#define VICEberg_VK_F          ((uint8_t)0x46u)
#define VICEberg_VK_G          ((uint8_t)0x47u)
#define VICEberg_VK_H          ((uint8_t)0x48u)
#define VICEberg_VK_I          ((uint8_t)0x49u)
#define VICEberg_VK_J          ((uint8_t)0x4Au)
#define VICEberg_VK_K          ((uint8_t)0x4Bu)
#define VICEberg_VK_L          ((uint8_t)0x4Cu)
#define VICEberg_VK_M          ((uint8_t)0x4Du)
#define VICEberg_VK_N          ((uint8_t)0x4Eu)
#define VICEberg_VK_O          ((uint8_t)0x4Fu)
#define VICEberg_VK_P          ((uint8_t)0x50u)
#define VICEberg_VK_Q          ((uint8_t)0x51u)
#define VICEberg_VK_R          ((uint8_t)0x52u)
#define VICEberg_VK_S          ((uint8_t)0x53u)
#define VICEberg_VK_T          ((uint8_t)0x54u)
#define VICEberg_VK_U          ((uint8_t)0x55u)
#define VICEberg_VK_V          ((uint8_t)0x56u)
#define VICEberg_VK_W          ((uint8_t)0x57u)
#define VICEberg_VK_X          ((uint8_t)0x58u)
#define VICEberg_VK_Y          ((uint8_t)0x59u)
#define VICEberg_VK_Z          ((uint8_t)0x5Au)

#define VICEberg_VK_NUMPAD0    ((uint8_t)0x60u)
#define VICEberg_VK_NUMPAD1    ((uint8_t)0x61u)
#define VICEberg_VK_NUMPAD2    ((uint8_t)0x62u)
#define VICEberg_VK_NUMPAD3    ((uint8_t)0x63u)
#define VICEberg_VK_NUMPAD4    ((uint8_t)0x64u)
#define VICEberg_VK_NUMPAD5    ((uint8_t)0x65u)
#define VICEberg_VK_NUMPAD6    ((uint8_t)0x66u)
#define VICEberg_VK_NUMPAD7    ((uint8_t)0x67u)
#define VICEberg_VK_NUMPAD8    ((uint8_t)0x68u)
#define VICEberg_VK_NUMPAD9    ((uint8_t)0x69u)
#define VICEberg_VK_MULTIPLY   ((uint8_t)0x6Au)
#define VICEberg_VK_ADD        ((uint8_t)0x6Bu)
#define VICEberg_VK_SUBTRACT   ((uint8_t)0x6Du)
#define VICEberg_VK_DECIMAL    ((uint8_t)0x6Eu)
#define VICEberg_VK_DIVIDE     ((uint8_t)0x6Fu)

#define VICEberg_VK_F1         ((uint8_t)0x70u)
#define VICEberg_VK_F2         ((uint8_t)0x71u)
#define VICEberg_VK_F3         ((uint8_t)0x72u)
#define VICEberg_VK_F4         ((uint8_t)0x73u)
#define VICEberg_VK_F5         ((uint8_t)0x74u)
#define VICEberg_VK_F6         ((uint8_t)0x75u)
#define VICEberg_VK_F7         ((uint8_t)0x76u)
#define VICEberg_VK_F8         ((uint8_t)0x77u)
#define VICEberg_VK_F9         ((uint8_t)0x78u)
#define VICEberg_VK_F10        ((uint8_t)0x79u)
#define VICEberg_VK_F11        ((uint8_t)0x7Au)
#define VICEberg_VK_F12        ((uint8_t)0x7Bu)

#define VICEberg_VK_LSHIFT     ((uint8_t)0xA0u)
#define VICEberg_VK_RSHIFT     ((uint8_t)0xA1u)
#define VICEberg_VK_LCONTROL   ((uint8_t)0xA2u)
#define VICEberg_VK_RCONTROL   ((uint8_t)0xA3u)
#define VICEberg_VK_LMENU      ((uint8_t)0xA4u)
#define VICEberg_VK_RMENU      ((uint8_t)0xA5u)

#define VICEberg_VK_OEM_1      ((uint8_t)0xBAu)
#define VICEberg_VK_OEM_PLUS   ((uint8_t)0xBBu)
#define VICEberg_VK_OEM_COMMA  ((uint8_t)0xBCu)
#define VICEberg_VK_OEM_MINUS  ((uint8_t)0xBDu)
#define VICEberg_VK_OEM_PERIOD ((uint8_t)0xBEu)
#define VICEberg_VK_OEM_2      ((uint8_t)0xBFu)
#define VICEberg_VK_OEM_3      ((uint8_t)0xC0u)
#define VICEberg_VK_OEM_4      ((uint8_t)0xDBu)
#define VICEberg_VK_OEM_5      ((uint8_t)0xDCu)
#define VICEberg_VK_OEM_6      ((uint8_t)0xDDu)
#define VICEberg_VK_OEM_7      ((uint8_t)0xDEu)

#define VICEberg_VK_GAMEPAD_A                        ((uint8_t)0xC3u)
#define VICEberg_VK_GAMEPAD_B                        ((uint8_t)0xC4u)
#define VICEberg_VK_GAMEPAD_X                        ((uint8_t)0xC5u)
#define VICEberg_VK_GAMEPAD_Y                        ((uint8_t)0xC6u)
#define VICEberg_VK_GAMEPAD_RIGHT_SHOULDER           ((uint8_t)0xC7u)
#define VICEberg_VK_GAMEPAD_LEFT_SHOULDER            ((uint8_t)0xC8u)
#define VICEberg_VK_GAMEPAD_LEFT_TRIGGER             ((uint8_t)0xC9u)
#define VICEberg_VK_GAMEPAD_RIGHT_TRIGGER            ((uint8_t)0xCAu)
#define VICEberg_VK_GAMEPAD_DPAD_UP                  ((uint8_t)0xCBu)
#define VICEberg_VK_GAMEPAD_DPAD_DOWN                ((uint8_t)0xCCu)
#define VICEberg_VK_GAMEPAD_DPAD_LEFT                ((uint8_t)0xCDu)
#define VICEberg_VK_GAMEPAD_DPAD_RIGHT               ((uint8_t)0xCEu)
#define VICEberg_VK_GAMEPAD_MENU                     ((uint8_t)0xCFu)
#define VICEberg_VK_GAMEPAD_VIEW                     ((uint8_t)0xD0u)
#define VICEberg_VK_GAMEPAD_LEFT_THUMBSTICK_BUTTON   ((uint8_t)0xD1u)
#define VICEberg_VK_GAMEPAD_RIGHT_THUMBSTICK_BUTTON  ((uint8_t)0xD2u)

/* Event flags. */
#define VICEberg_EVENT_DEFERRED     (1u << 0)
#define VICEberg_EVENT_EXCLUDE_SELF (1u << 1)

/* File watcher constants. */
#define VICEberg_PLAN_AS_USUAL      0u
#define VICEberg_PLAN_PREFIX        1u
#define VICEberg_PLAN_SKIP          2u
#define VICEberg_PATH_DSTORAGE      0u
#define VICEberg_PATH_READFILE      1u
#define VICEberg_COMPRESSION_NONE   0u
#define VICEberg_COMPRESSION_ZLIB   1u
#define VICEberg_COMPRESSION_BCPACK 2u

/* --- Actions --- */

typedef uint32_t VICEberg_action_id_t;
typedef void (*VICEberg_action_fn)(uintptr_t user, VICEberg_action_id_t id);

typedef struct VICEberg_key_chord {
    uint8_t vk;
    uint8_t modifiers;
} VICEberg_key_chord_t;

typedef struct VICEberg_pad_chord {
    uint32_t buttons;
} VICEberg_pad_chord_t;

typedef struct VICEberg_action_desc {
    uint32_t size;
    VICEberg_utf8_t id;
    VICEberg_utf8_t label;
    VICEberg_utf8_t description;
    VICEberg_key_chord_t default_key;
    bool consume;
    VICEberg_pad_chord_t default_pad;
    VICEberg_action_fn callback;
    uintptr_t user;
} VICEberg_action_desc_t;

typedef struct VICEberg_actions_api {
    uintptr_t ctx;
    VICEberg_action_id_t (*register_action)(uintptr_t ctx, const VICEberg_action_desc_t *desc);
} VICEberg_actions_api_t;

typedef struct VICEberg_actions_ext_api {
    uintptr_t ctx;
    bool (*is_down)(uintptr_t ctx, VICEberg_action_id_t id);
    bool (*get_binding)(
        uintptr_t ctx,
        VICEberg_action_id_t id,
        VICEberg_key_chord_t *out_key,
        VICEberg_pad_chord_t *out_pad);
    size_t (*format_binding)(uintptr_t ctx, VICEberg_action_id_t id, uint8_t *buf, size_t cap);
} VICEberg_actions_ext_api_t;

/* --- Config --- */

typedef uint32_t VICEberg_config_id_t;
typedef void (*VICEberg_config_bool_fn)(uintptr_t user, VICEberg_config_id_t id, bool value);
typedef void (*VICEberg_config_int_fn)(uintptr_t user, VICEberg_config_id_t id, int64_t value);
typedef void (*VICEberg_config_float_fn)(uintptr_t user, VICEberg_config_id_t id, double value);
typedef void (*VICEberg_config_choice_fn)(uintptr_t user, VICEberg_config_id_t id, uint32_t index);
typedef void (*VICEberg_config_button_fn)(uintptr_t user, VICEberg_config_id_t id);

typedef struct VICEberg_config_api {
    uintptr_t ctx;
    VICEberg_config_id_t (*register_bool)(
        uintptr_t ctx,
        VICEberg_utf8_t key,
        VICEberg_utf8_t label,
        VICEberg_utf8_t description,
        bool default_val,
        VICEberg_config_bool_fn on_change,
        uintptr_t user);
    VICEberg_config_id_t (*register_int)(
        uintptr_t ctx,
        VICEberg_utf8_t key,
        VICEberg_utf8_t label,
        VICEberg_utf8_t description,
        int64_t default_val,
        int64_t min_val,
        int64_t max_val,
        int64_t step,
        VICEberg_config_int_fn on_change,
        uintptr_t user);
    VICEberg_config_id_t (*register_float)(
        uintptr_t ctx,
        VICEberg_utf8_t key,
        VICEberg_utf8_t label,
        VICEberg_utf8_t description,
        double default_val,
        double min_val,
        double max_val,
        double step,
        VICEberg_config_float_fn on_change,
        uintptr_t user);
    VICEberg_config_id_t (*register_choice)(
        uintptr_t ctx,
        VICEberg_utf8_t key,
        VICEberg_utf8_t label,
        VICEberg_utf8_t description,
        const VICEberg_utf8_t *options,
        size_t option_count,
        uint32_t default_index,
        VICEberg_config_choice_fn on_change,
        uintptr_t user);
    VICEberg_config_id_t (*register_button)(
        uintptr_t ctx,
        VICEberg_utf8_t key,
        VICEberg_utf8_t label,
        VICEberg_utf8_t description,
        VICEberg_config_button_fn on_press,
        uintptr_t user);
    bool (*get_bool)(uintptr_t ctx, VICEberg_config_id_t id);
    bool (*set_bool)(uintptr_t ctx, VICEberg_config_id_t id, bool value);
    int64_t (*get_int)(uintptr_t ctx, VICEberg_config_id_t id);
    bool (*set_int)(uintptr_t ctx, VICEberg_config_id_t id, int64_t value);
    double (*get_float)(uintptr_t ctx, VICEberg_config_id_t id);
    bool (*set_float)(uintptr_t ctx, VICEberg_config_id_t id, double value);
    uint32_t (*get_choice)(uintptr_t ctx, VICEberg_config_id_t id);
    bool (*set_choice)(uintptr_t ctx, VICEberg_config_id_t id, uint32_t index);
} VICEberg_config_api_t;

/* --- Natives, Memory, Hooks --- */

typedef struct VICEberg_natives_api {
    uint64_t (*resolve)(VICEberg_utf8_t name);
    bool (*exists)(uint64_t hash);
    bool (*invoke)(
        uint64_t hash,
        const uint64_t *args,
        size_t arg_count,
        uint64_t *results,
        size_t result_cap);
    bool (*on_script_thread)(void);
    uintptr_t (*script_thread)(void);
} VICEberg_natives_api_t;

typedef struct VICEberg_memory_api {
    bool (*read)(uintptr_t addr, uint8_t *out, size_t len);
    bool (*write)(uintptr_t addr, const uint8_t *data, size_t len);
    bool (*is_readable)(uintptr_t addr, size_t len);
    uintptr_t (*find_pattern)(uintptr_t start, size_t len, VICEberg_utf8_t pattern);
    bool (*call_win64)(
        uintptr_t func,
        const uint64_t *args,
        size_t arg_count,
        uint64_t *out_rax,
        uint32_t *out_signal);
    uintptr_t (*title_tls_block)(void);
    uint32_t (*win32_tid)(void);
} VICEberg_memory_api_t;

typedef bool (*VICEberg_script_observer_fn)(uintptr_t user, uintptr_t thread, uint32_t frame);
typedef void (*VICEberg_guarded_fn)(uintptr_t arg);

typedef struct VICEberg_memory_ext_api {
    uintptr_t ctx;
    bool (*run_guarded)(
        uintptr_t ctx,
        VICEberg_guarded_fn func,
        uintptr_t arg,
        uint32_t *out_signal,
        uintptr_t *out_addr);
    uintptr_t (*current_script_thread)(uintptr_t ctx);
    uint64_t (*register_script_observer)(
        uintptr_t ctx,
        VICEberg_script_observer_fn cb,
        uintptr_t user);
    bool (*unregister_script_observer)(uintptr_t ctx, uint64_t handle);
    bool (*patch_live)(
        uintptr_t ctx,
        uintptr_t addr,
        const uint8_t *expected,
        const uint8_t *new_bytes,
        size_t len);
    void (*output_size)(uintptr_t ctx, uint32_t *out_w, uint32_t *out_h);
} VICEberg_memory_ext_api_t;

/* Saved Win64 register frame (0x190 bytes, 8-byte aligned). */
typedef struct VICEberg_regs {
    uint64_t xmm[16][2];
    uint64_t rsp;
    uint64_t r15;
    uint64_t r14;
    uint64_t r13;
    uint64_t r12;
    uint64_t rbp;
    uint64_t rdi;
    uint64_t rsi;
    uint64_t rbx;
    uint64_t r11;
    uint64_t r10;
    uint64_t r9;
    uint64_t r8;
    uint64_t rdx;
    uint64_t rcx;
    uint64_t rax;
    uint64_t flags;
    uint64_t ret;
} VICEberg_regs_t;

/* Linux System V ABI hook callback. */
typedef void (*VICEberg_hook_callback_fn)(uintptr_t user, VICEberg_regs_t *regs);

typedef struct VICEberg_hooks_api {
    uintptr_t ctx;
    bool (*stage_patch)(
        uintptr_t ctx,
        uintptr_t addr,
        const uint8_t *expected,
        const uint8_t *new_bytes,
        size_t len);
    bool (*stage_entry)(
        uintptr_t ctx,
        uintptr_t addr,
        const uint8_t *expected,
        size_t expected_len,
        VICEberg_hook_callback_fn before,
        VICEberg_hook_callback_fn after,
        uintptr_t user,
        const uint64_t *gate);
    bool (*stage_call)(
        uintptr_t ctx,
        uintptr_t site,
        uintptr_t target,
        VICEberg_hook_callback_fn before,
        VICEberg_hook_callback_fn after,
        uintptr_t user,
        const uint64_t *gate,
        bool skippable);
    bool (*install_detour)(
        uintptr_t ctx,
        uintptr_t target,
        const uint8_t *expected,
        size_t expected_len,
        uintptr_t detour,
        uintptr_t *out_trampoline);
    bool (*remove_detour)(uintptr_t ctx, uintptr_t target);
    uintptr_t (*trampoline_for)(uintptr_t addr);
    uintptr_t (*alloc_near_stub)(const uint8_t *code, size_t len);
} VICEberg_hooks_api_t;

/* --- Input --- */

typedef struct VICEberg_pad {
    uint32_t buttons;
    float left_trigger;
    float right_trigger;
    float left_x;
    float left_y;
    float right_x;
    float right_y;
} VICEberg_pad_t;

typedef struct VICEberg_input_api {
    uintptr_t ctx;
    bool (*focus)(uintptr_t ctx, bool active);
    void (*block_title)(uintptr_t ctx, uint32_t mask);
    bool (*is_key_down)(uint8_t vk);
    bool (*pad_state)(uint32_t slot, VICEberg_pad_t *out);
    VICEberg_pad_vendor_t (*pad_vendor)(uint32_t slot);
    bool (*pointer_pos)(float *out_x, float *out_y);
    void (*set_cursor_visible)(uintptr_t ctx, bool visible);
    bool (*window_focused)(void);
} VICEberg_input_api_t;

/* --- Overlay --- */

typedef void (*VICEberg_shape_fn)(
    uintptr_t ctx, float, float, float, float, float, float, float, float, float);
typedef void (*VICEberg_outline_fn)(
    uintptr_t ctx, float, float, float, float, float, float, float, float, float, float);

typedef struct VICEberg_mesh_vertex {
    float x;
    float y;
    float u;
    float v;
    float r;
    float g;
    float b;
    float a;
} VICEberg_mesh_vertex_t;

typedef struct VICEberg_overlay {
    uint32_t size;
    uintptr_t ctx;
    float width;
    float height;
    VICEberg_shape_fn rect;
    VICEberg_outline_fn outline;
    VICEberg_shape_fn line;
    void (*text)(
        uintptr_t ctx, float x, float y, VICEberg_utf8_t text, float scale,
        float r, float g, float b, float a, int32_t align);
    void (*measure)(
        uintptr_t ctx, VICEberg_utf8_t text, float scale, float *out_w, float *out_h);
    int32_t (*image)(
        uintptr_t ctx, VICEberg_utf8_t path, float x, float y, float w, float h,
        float r, float g, float b, float a);
    void (*push_clip)(uintptr_t ctx, float x, float y, float w, float h);
    void (*pop_clip)(uintptr_t ctx);
    uint32_t (*canvas_create)(uintptr_t ctx, uint32_t width, uint32_t height);
    int32_t (*canvas_update)(
        uintptr_t ctx, uint32_t id, const uint8_t *rgba, size_t byte_len, uint32_t stride_bytes);
    int32_t (*canvas_draw)(
        uintptr_t ctx, uint32_t id, float x, float y, float w, float h,
        float r, float g, float b, float a);
    void (*canvas_destroy)(uintptr_t ctx, uint32_t id);
    int32_t (*image_add)(
        uintptr_t ctx, VICEberg_utf8_t path, float x, float y, float w, float h,
        float r, float g, float b, float a);
    int32_t (*image_release)(uintptr_t ctx, VICEberg_utf8_t path);
    int32_t (*image_load_memory)(
        uintptr_t ctx, uint64_t key, const uint8_t *bytes, size_t len,
        uint32_t *out_w, uint32_t *out_h);
    int32_t (*image_draw_memory)(
        uintptr_t ctx, uint64_t key, float x, float y, float w, float h,
        float r, float g, float b, float a, int32_t additive);
    int32_t (*image_release_memory)(uintptr_t ctx, uint64_t key);
    int32_t (*canvas_update_rect)(
        uintptr_t ctx, uint32_t id, uint32_t x, uint32_t y, uint32_t w, uint32_t h,
        const uint8_t *rgba, size_t byte_len, uint32_t stride_bytes);
    int32_t (*canvas_draw_add)(
        uintptr_t ctx, uint32_t id, float x, float y, float w, float h,
        float r, float g, float b, float a);
    void (*circle)(
        uintptr_t ctx, float cx, float cy, float radius,
        float r, float g, float b, float a, float thickness);
    void (*triangle)(
        uintptr_t ctx, float x0, float y0, float x1, float y1, float x2, float y2,
        float r, float g, float b, float a);
    void (*rect_gradient)(
        uintptr_t ctx, float x, float y, float w, float h, const float (*corners)[4]);
    void (*draw_mesh)(
        uintptr_t ctx, uint32_t canvas_id, const VICEberg_mesh_vertex_t *vertices,
        size_t vertex_count, const uint32_t *indices, size_t index_count);
} VICEberg_overlay_t;

/* --- Audio --- */

typedef void (*VICEberg_pcm_tap_fn)(
    uintptr_t user, uint32_t rate, uint16_t channels, float *samples, size_t sample_count);

typedef struct VICEberg_audio_api {
    uintptr_t ctx;
    bool (*clip_play_file)(uintptr_t ctx, uint32_t slot, VICEberg_utf8_t path, float gain);
    bool (*clip_play_pcm)(
        uintptr_t ctx, uint32_t slot, uint32_t rate, uint16_t channels,
        const float *samples, size_t sample_count, float gain);
    void (*clip_set_volume)(uintptr_t ctx, uint32_t slot, float gain);
    void (*clip_stop)(uintptr_t ctx, uint32_t slot);
    bool (*clip_is_playing)(uintptr_t ctx, uint32_t slot);

    uint32_t (*stream_open)(uintptr_t ctx, uint32_t rate, uint16_t channels, float gain);
    size_t (*stream_write)(
        uintptr_t ctx, uint32_t handle, const float *samples, size_t sample_count);
    size_t (*stream_queued)(uintptr_t ctx, uint32_t handle);
    void (*stream_set_volume)(uintptr_t ctx, uint32_t handle, float gain);
    bool (*stream_set_paused)(uintptr_t ctx, uint32_t handle, bool paused);
    bool (*stream_flush)(uintptr_t ctx, uint32_t handle);
    void (*stream_close)(uintptr_t ctx, uint32_t handle);

    void (*spatial_set_listener)(uintptr_t ctx, float x, float y, float z, float yaw_rad);
    uint32_t (*spatial_play_at)(
        uintptr_t ctx, const float *samples, size_t sample_count, uint32_t rate,
        uint16_t channels, float x, float y, float z, float near_dist, float far_dist,
        float volume);
    bool (*spatial_move_voice)(uintptr_t ctx, uint32_t voice, float x, float y, float z);
    bool (*spatial_set_volume)(uintptr_t ctx, uint32_t voice, float volume);
    bool (*spatial_set_filter)(uintptr_t ctx, uint32_t voice, float cutoff_hz);
    bool (*spatial_stop_voice)(uintptr_t ctx, uint32_t voice);
    bool (*spatial_is_playing)(uintptr_t ctx, uint32_t voice);

    uint64_t (*register_apu_tap)(uintptr_t ctx, VICEberg_pcm_tap_fn callback, uintptr_t user);
    bool (*unregister_apu_tap)(uintptr_t ctx, uint64_t handle);
} VICEberg_audio_api_t;

/* --- Events & World --- */

typedef void (*VICEberg_event_fn)(uintptr_t user, VICEberg_utf8_t name, VICEberg_utf8_t payload);

typedef struct VICEberg_events_api {
    uintptr_t ctx;
    uint64_t (*subscribe)(
        uintptr_t ctx, VICEberg_utf8_t name, VICEberg_event_fn callback, uintptr_t user);
    bool (*unsubscribe)(uintptr_t ctx, uint64_t handle);
    bool (*emit)(uintptr_t ctx, VICEberg_utf8_t name, VICEberg_utf8_t payload, uint32_t flags);
} VICEberg_events_api_t;

typedef struct VICEberg_read_info {
    uint32_t size;
    uint32_t path_kind;
    uint32_t compression;
    uint64_t offset;
    uint64_t source_size;
    uint64_t destination_size;
    uint64_t destination;
    const uint8_t *name;
    size_t name_len;
} VICEberg_read_info_t;

typedef struct VICEberg_read_plan {
    uint32_t kind;
    uint64_t len;
    uint64_t cookie;
} VICEberg_read_plan_t;

typedef struct VICEberg_file_watcher {
    uint32_t size;
    uint64_t (*on_open)(uintptr_t user, const uint8_t *path, size_t path_len, uint64_t file_len);
    void (*on_close)(uintptr_t user, uint64_t token);
    VICEberg_read_plan_t (*before_read)(
        uintptr_t user, uint64_t token, const VICEberg_read_info_t *read);
    int64_t (*after_read)(
        uintptr_t user, uint64_t token, const VICEberg_read_info_t *read,
        uint8_t *out, size_t out_len, size_t filled, uint64_t cookie);
} VICEberg_file_watcher_t;

typedef void (*VICEberg_vk_proc_fn)(void);
typedef VICEberg_vk_proc_fn (*VICEberg_vk_get_device_proc_addr_fn)(
    uintptr_t device, const char *name);

typedef struct VICEberg_pre_upscale_frame {
    uint32_t size;
    uintptr_t device;
    uintptr_t physical_device;
    VICEberg_vk_get_device_proc_addr_fn get_device_proc_addr;
    uintptr_t cmd;
    uint64_t color_image;
    uint32_t color_width;
    uint32_t color_height;
    uint64_t depth_image;
    uint64_t motion_image;
    uint64_t output_image;
} VICEberg_pre_upscale_frame_t;

typedef void (*VICEberg_pre_upscale_hook_fn)(
    uintptr_t user, const VICEberg_pre_upscale_frame_t *frame);

typedef struct VICEberg_world_api {
    uintptr_t ctx;
    uint64_t (*watch_files)(uintptr_t ctx, const VICEberg_file_watcher_t *watcher, uintptr_t user);
    bool (*unwatch_files)(uintptr_t ctx, uint64_t handle);
    uint64_t (*register_vfs_override)(
        uintptr_t ctx, VICEberg_utf8_t path_suffix, uint64_t file_offset,
        const uint8_t *data, size_t len);
    bool (*unregister_vfs_override)(uintptr_t ctx, uint64_t handle);
    uint64_t (*register_pre_upscale)(
        uintptr_t ctx, VICEberg_pre_upscale_hook_fn callback, uintptr_t user);
    bool (*unregister_pre_upscale)(uintptr_t ctx, uint64_t handle);
} VICEberg_world_api_t;

/* --- GPU Ext (ABI v1.1) --- */

typedef struct VICEberg_external_overlay_frame {
    uint32_t width;
    uint32_t height;
    uint64_t generation;
    const uint8_t *rgba_ptr;
    size_t rgba_len;
    float placement[4];
} VICEberg_external_overlay_frame_t;

typedef bool (*VICEberg_external_overlay_provider_fn)(
    uintptr_t user,
    uint32_t width,
    uint32_t height,
    VICEberg_external_overlay_frame_t *out_frame);

typedef void (*VICEberg_card_grab_notify_fn)(uintptr_t user);

typedef void (*VICEberg_card_grab_take_fn)(
    uintptr_t user,
    uint32_t seq,
    uint32_t width,
    uint32_t height,
    bool has_rect,
    const uint32_t (*rect)[4],
    const uint8_t *rgba_ptr,
    size_t rgba_len);

typedef void (*VICEberg_custom_bc7_patch_fn)(
    uint8_t *rgba,
    size_t w,
    size_t h,
    size_t y0,
    size_t uv_w,
    size_t uv_h,
    uint64_t name_hash,
    uintptr_t user_data);

typedef struct VICEberg_gpu_ext_api {
    uintptr_t ctx;
    void (*set_external_overlay)(
        uintptr_t ctx,
        VICEberg_external_overlay_provider_fn provider,
        uintptr_t user);
    void (*card_grab_set_notify)(
        uintptr_t ctx,
        VICEberg_card_grab_notify_fn cb,
        uintptr_t user);
    bool (*card_grab_last_extent)(uintptr_t ctx, uint32_t *out_w, uint32_t *out_h);
    void (*card_grab_request_cropped)(
        uintptr_t ctx,
        uint32_t seq,
        bool has_rect,
        const uint32_t (*rect)[4]);
    bool (*card_grab_has_ready)(uintptr_t ctx);
    bool (*card_grab_take_cropped)(
        uintptr_t ctx,
        VICEberg_card_grab_take_fn cb,
        uintptr_t user);
    void (*tex_set_enabled)(uintptr_t ctx, bool on);
    bool (*tex_enabled)(uintptr_t ctx);
    bool (*tex_set_mask_colours_styled)(
        uintptr_t ctx,
        uint64_t name_hash,
        uint8_t zones_present,
        const uint8_t (*zones_rgb)[3][3],
        bool has_eye,
        const uint8_t (*eye_rgb)[3],
        uint8_t eye_style);
    bool (*tex_set_eye_scope)(uintptr_t ctx, uint8_t scope);
    bool (*tex_set_eye_colour)(
        uintptr_t ctx,
        uint8_t lead,
        bool has_rgb,
        const uint8_t (*rgb)[3]);
    bool (*tex_set_player_eye)(uintptr_t ctx, bool has_rgb, const uint8_t (*rgb)[3]);
    uint64_t (*tex_private_eye_texture)(uintptr_t ctx);
    void (*tex_register_custom_bc7)(
        uintptr_t ctx,
        uint64_t name_hash,
        float v_min,
        float v_max,
        VICEberg_custom_bc7_patch_fn patch,
        uintptr_t user_data);
    bool (*tex_bump_custom_bc7)(uintptr_t ctx, uint64_t name_hash);
} VICEberg_gpu_ext_api_t;

/* --- ABI v1.2: fibers, drawing from the tick, input and native extras --- */

typedef void (*VICEberg_fiber_fn)(uintptr_t user);

typedef struct VICEberg_fibers_api {
    uintptr_t ctx;
    /* Starts entry(user) on its own stack, resumed on the script thread each tick; 0 when refused. */
    uint64_t (*spawn)(uintptr_t ctx, VICEberg_fiber_fn entry, uintptr_t user);
    bool (*cancel)(uintptr_t ctx, uint64_t handle);
    /* From inside a fiber: yield for at least ms (0 = next tick). False outside a fiber. */
    bool (*wait)(uintptr_t ctx, double ms);
} VICEberg_fibers_api_t;

/* Drawn from the tick or a fiber, shown on the next overlay frames; each tick replaces the last. */
typedef struct VICEberg_draw2d_api {
    uintptr_t ctx;
    void (*rect)(uintptr_t ctx, float x, float y, float w, float h, uint32_t rgba);
    void (*line)(uintptr_t ctx, float x0, float y0, float x1, float y1, float thickness, uint32_t rgba);
    void (*circle)(uintptr_t ctx, float cx, float cy, float radius, uint32_t rgba);
    /* align: 0 left, 1 centre, 2 right. */
    void (*text)(uintptr_t ctx, VICEberg_utf8_t text, float x, float y, float scale, uint32_t rgba, int32_t align);
    int32_t (*create_texture)(uintptr_t ctx, VICEberg_utf8_t path);
    int32_t (*create_texture_memory)(uintptr_t ctx, const uint8_t *data, size_t len);
    bool (*release_texture)(uintptr_t ctx, int32_t id);
    void (*draw_image)(uintptr_t ctx, int32_t id, float x, float y, float w, float h, float alpha);
    void (*draw_image_add)(uintptr_t ctx, int32_t id, float x, float y, float w, float h, uint32_t rgba);
} VICEberg_draw2d_api_t;

typedef struct VICEberg_input_ext_api {
    uintptr_t ctx;
    /* Keeps vk from the title for this frame. */
    void (*block_key)(uintptr_t ctx, uint8_t vk);
    bool (*inject_key)(uintptr_t ctx, uint8_t vk, bool down);
    void (*set_want_text)(uintptr_t ctx, bool want);
    size_t (*drain_typed)(uintptr_t ctx, uint32_t *out, size_t cap);
    bool (*focus_held)(uintptr_t ctx);
    /* While on, pad buttons and triggers also reach on_key as VICEberg_VK_GAMEPAD_* edges. */
    void (*set_pad_keys)(uintptr_t ctx, bool on);
} VICEberg_input_ext_api_t;

typedef struct VICEberg_natives_ext_api {
    uintptr_t ctx;
    size_t (*count)(uintptr_t ctx);
    /* Name of native hash into out (no NUL); returns its full length, 0 when unknown. */
    size_t (*name_of)(uintptr_t ctx, uint64_t hash, uint8_t *out, size_t cap);
    /* Up to cap match addresses into out; returns the total number of matches. */
    size_t (*find_pattern_all)(uintptr_t ctx, uintptr_t start, size_t len, VICEberg_utf8_t pattern, uintptr_t *out, size_t cap);
} VICEberg_natives_ext_api_t;

/* --- Texture layers (ABI v1.3) --- */

/* A picture for every RGBA8 texture of exactly width x height the title draws or copies into. */
typedef struct VICEberg_texture_layer {
    uint32_t size; /* sizeof(VICEberg_texture_layer_t) */
    uint32_t width;
    uint32_t height;
    uint32_t box_count; /* 0 lays the whole picture */
    /* width * height * 4 bytes, top row first, in the texture's own encoding; copied by set. */
    const uint8_t *rgba;
    size_t rgba_len;
    /* The parts laid, as left, top, right, bottom. */
    const uint32_t (*boxes)[4];
} VICEberg_texture_layer_t;

typedef struct VICEberg_texture_layers_api {
    uintptr_t ctx;
    /* Lays layer each time the title is done with such a texture; false when refused. */
    bool (*set)(uintptr_t ctx, const VICEberg_texture_layer_t *layer);
    bool (*clear)(uintptr_t ctx, uint32_t width, uint32_t height);
    /* How often the layer was laid; stays 0 while the title has no such texture. */
    uint64_t (*laid)(uintptr_t ctx, uint32_t width, uint32_t height);
} VICEberg_texture_layers_api_t;

/* --- ABI v1.4: screens and programs --- */

/* A screen is a picture the title draws by itself at a given size (the in-game phone's 512x1024
   screen, for one). A watcher names a size; for every screen of that size it can read a region
   back and paint pixels over what the title drew, when the title stops drawing into it. A read
   sees what the title drew, without paints. A screen is named by a nonzero id that stays the same
   while the title keeps the picture. */
#define VICEberg_SCREEN_WATCHER_SIZE_V1_4 40u
#define VICEberg_SCREEN_PAINT_SIZE_V1_4 64u
/* The pixels are laid over the picture by their alpha, in place of replacing it. */
#define VICEberg_SCREEN_PAINT_BLEND 1u
#define VICEberg_SCREEN_PAINT_MOST_POINTS 16u

/* A read is done: rgba is the region's rows, read_width * 4 bytes each, valid for the call only.
   Called on a thread of its own, never a title thread. */
typedef void (*VICEberg_screen_read_fn)(uintptr_t user, uint64_t screen, const uint8_t *rgba, size_t len);

typedef struct VICEberg_screen_watcher {
    uint32_t size; /* sizeof(VICEberg_screen_watcher_t) */
    uint32_t width;
    uint32_t height;
    /* The region read back; a zero read_width reads nothing. */
    uint32_t read_x;
    uint32_t read_y;
    uint32_t read_width;
    uint32_t read_height;
    /* The least time between two reads of one screen. */
    uint32_t read_every_ms;
    VICEberg_screen_read_fn on_read;
} VICEberg_screen_watcher_t;

/* Each of red, green and blue within tolerance of colour. */
typedef struct VICEberg_screen_point {
    uint32_t x;
    uint32_t y;
    uint8_t colour[3];
    uint8_t tolerance;
} VICEberg_screen_point_t;

typedef struct VICEberg_screen_paint {
    uint32_t size; /* sizeof(VICEberg_screen_paint_t) */
    uint32_t x;
    uint32_t y;
    uint32_t width; /* 0, or null pixels, stops painting on screen */
    uint32_t height;
    uint32_t stride; /* at least width * 4 */
    uint64_t screen; /* an id from a read, or 0 for every screen of the watcher's size */
    const uint8_t *pixels;
    uint32_t flags; /* VICEberg_SCREEN_PAINT_BLEND, or 0 */
    /* Shown only while at least when_needed of the when_count points have their colour in the
       title's own picture of that frame; 0 needed shows it always. */
    uint32_t when_needed;
    uint32_t when_count; /* at most VICEberg_SCREEN_PAINT_MOST_POINTS */
    const VICEberg_screen_point_t *when;
} VICEberg_screen_paint_t;

typedef struct VICEberg_screens_api {
    uintptr_t ctx;
    /* Copies watcher; a nonzero handle, or 0 if refused. */
    uint64_t (*watch)(uintptr_t ctx, const VICEberg_screen_watcher_t *watcher, uintptr_t user);
    /* Removes one of this mod's watchers and its paints; removed at shutdown too. */
    bool (*unwatch)(uintptr_t ctx, uint64_t handle);
    /* Sets what one of this mod's watchers paints on a screen; the pixels are copied. */
    bool (*paint)(uintptr_t ctx, uint64_t handle, const VICEberg_screen_paint_t *paint);
} VICEberg_screens_api_t;

/* Programs started from a helper that began before the card opened, so a program does not wait
   on the card. They hold only the descriptors they are given, and are cut off from the network as
   the title is unless they ask for it with VICEberg_PROGRAM_NETWORK, which only a mod whose
   mod.toml says network = true may do. */
#define VICEberg_PROGRAM_RUN_SIZE_V1_4 32u
#define VICEberg_PROGRAM_STARTED_SIZE_V1_4 48u
#define VICEberg_PROGRAM_RUN_MOST_EXTRA 8u
#define VICEberg_PROGRAM_NETWORK 1u

typedef struct VICEberg_program_run {
    uint32_t size; /* sizeof(VICEberg_program_run_t) */
    uint32_t argc; /* the program, found on PATH, then its arguments */
    const char *const *argv;
    int32_t input; /* the program's input, lent for the call, or -1 */
    uint32_t extra; /* outputs past its errors, at most VICEberg_PROGRAM_RUN_MOST_EXTRA: fds 3 on */
    uint32_t flags; /* VICEberg_PROGRAM_NETWORK, or 0 */
} VICEberg_program_run_t;

typedef struct VICEberg_program_started {
    uint32_t size; /* sizeof(VICEberg_program_started_t), set by the caller */
    uint32_t pid;
    int32_t output; /* read ends, the caller's to close */
    int32_t errors;
    int32_t extra[8]; /* the first `extra` are set */
} VICEberg_program_started_t;

typedef struct VICEberg_programs_api {
    uintptr_t ctx;
    /* 0, or an errno: EINVAL refused, ENOENT not found, ENOSYS no helper, EACCES the network
       without network = true in mod.toml, ENETUNREACH no network to give. */
    int32_t (*run)(uintptr_t ctx, const VICEberg_program_run_t *run, VICEberg_program_started_t *started);
} VICEberg_programs_api_t;

/* --- Root HostApi & ModCallbacks --- */

typedef struct VICEberg_host_api {
    uint32_t abi_version;
    uint32_t size;
    uintptr_t title_base;
    uint32_t title_image_size;
    uint32_t title_timestamp;
    VICEberg_utf8_t mod_id;
    VICEberg_utf8_t data_dir;
    uintptr_t ctx;
    void (*log)(uintptr_t ctx, VICEberg_log_level_t level, VICEberg_utf8_t msg);
    void (*toast)(uintptr_t ctx, VICEberg_utf8_t msg, uint32_t duration_ms);
    VICEberg_actions_api_t actions;
    VICEberg_config_api_t config;
    VICEberg_natives_api_t natives;
    VICEberg_memory_api_t memory;
    VICEberg_hooks_api_t hooks;
    VICEberg_input_api_t input;
    VICEberg_audio_api_t audio;
    VICEberg_events_api_t events;
    VICEberg_world_api_t world;
    VICEberg_utf8_t mod_dir;
    VICEberg_actions_ext_api_t actions_ext;
    VICEberg_memory_ext_api_t memory_ext;
    VICEberg_gpu_ext_api_t gpu_ext;
    /* ABI v1.2 */
    VICEberg_fibers_api_t fibers;
    VICEberg_draw2d_api_t draw2d;
    VICEberg_input_ext_api_t input_ext;
    VICEberg_natives_ext_api_t natives_ext;
    /* ABI v1.3 */
    VICEberg_texture_layers_api_t texture_layers;
    /* ABI v1.4 */
    VICEberg_screens_api_t screens;
    VICEberg_programs_api_t programs;
} VICEberg_host_api_t;

typedef struct VICEberg_mod_callbacks {
    uint32_t size;
    uintptr_t user;
    void (*tick)(uintptr_t user, uint32_t frame, double dt, bool player_ready);
    void (*overlay)(uintptr_t user, const VICEberg_overlay_t *surface);
    bool (*on_key)(uintptr_t user, uint8_t vk, bool down, uint16_t repeats, uint8_t modifiers);
    bool (*on_mouse)(uintptr_t user, uint8_t buttons, int32_t dx, int32_t dy, int32_t wheel);
    uint32_t (*on_gamepad)(uintptr_t user, uint32_t slot, bool connected, VICEberg_pad_t *pad);
    void (*shutdown)(uintptr_t user);
} VICEberg_mod_callbacks_t;

typedef bool (*VICEberg_mod_entry_fn)(
    const VICEberg_host_api_t *host,
    VICEberg_mod_callbacks_t *callbacks);

#if defined(__cplusplus)
#define VICEberg_STATIC_ASSERT(cond, msg) static_assert((cond), msg)
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#define VICEberg_STATIC_ASSERT(cond, msg) _Static_assert((cond), msg)
#else
#define VICEberg_STATIC_ASSERT(cond, msg)
#endif

#if defined(__x86_64__) || defined(__LP64__)
VICEberg_STATIC_ASSERT(sizeof(VICEberg_utf8_t) == 16, "VICEberg_utf8_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_key_chord_t) == 2, "VICEberg_key_chord_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_pad_chord_t) == 4, "VICEberg_pad_chord_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_action_desc_t) == 80, "VICEberg_action_desc_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_pad_t) == 28, "VICEberg_pad_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_regs_t) == 0x190, "VICEberg_regs_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_mesh_vertex_t) == 32, "VICEberg_mesh_vertex_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_overlay_t) == 208, "VICEberg_overlay_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_file_watcher_t) == 40, "VICEberg_file_watcher_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_read_info_t) == 64, "VICEberg_read_info_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_read_plan_t) == 24, "VICEberg_read_plan_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_pre_upscale_frame_t) == 80, "VICEberg_pre_upscale_frame_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_actions_ext_api_t) == 32, "VICEberg_actions_ext_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_memory_ext_api_t) == 56, "VICEberg_memory_ext_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_external_overlay_frame_t) == 48, "VICEberg_external_overlay_frame_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_gpu_ext_api_t) == 128, "VICEberg_gpu_ext_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_mod_callbacks_t) == 64, "VICEberg_mod_callbacks_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_fibers_api_t) == 32, "VICEberg_fibers_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_draw2d_api_t) == 80, "VICEberg_draw2d_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_input_ext_api_t) == 56, "VICEberg_input_ext_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_natives_ext_api_t) == 32, "VICEberg_natives_ext_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_screen_watcher_t) == 40, "VICEberg_screen_watcher_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_screen_paint_t) == 64, "VICEberg_screen_paint_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_screen_point_t) == 12, "VICEberg_screen_point_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_screens_api_t) == 32, "VICEberg_screens_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_program_run_t) == 32, "VICEberg_program_run_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_program_started_t) == 48, "VICEberg_program_started_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_programs_api_t) == 16, "VICEberg_programs_api_t size mismatch");
VICEberg_STATIC_ASSERT(sizeof(VICEberg_host_api_t) == 1216, "VICEberg_host_api_t size mismatch");
#endif

#ifdef __cplusplus
}
#endif

#endif /* VICEberg_MOD_H */
