/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define AT(type, object, offset) (*(type *)((uint8_t *)(object) + (offset)))
#define GAME(type, address) ((type)(game_base + (address)))

uintptr_t game_base;
static const uint8_t *types;
static uint32_t type_count;

enum {
    GuiLoading = 16699, GuiQuestMapDetailWindow = 50167, EventGuiManager = 100955,
    GuiManager = 150101, GuiResultPayOff = 207003, GuiCommonYNInfoWindow = 207936,
    GuiLobbyHudMapWindow = 223082,
    PlayObject = 119602, TransformObject = 72905, Rect = 162315, Panel = 223303,
};

typedef void (*Method)(void *, void *, uintptr_t);
typedef void *(*Getter)(void *, void *);
typedef void (*SetNumber)(void *, void *, unsigned);
typedef void (*SetValue)(void *, void *, const void *);

static bool possible_object(const void *address) {
    const uintptr_t value = (uintptr_t)address;
    return value >= 0x1000 && !(value & (sizeof(uintptr_t) - 1));
}

static bool is_instance(const void *object, unsigned expected) {
    if (!possible_object(object)) return false;
    const void *info = AT(const void *, object, 0);
    if (!possible_object(info)) return false;
    uintptr_t type = AT(uintptr_t, info, 0);
    uintptr_t start = (uintptr_t)types;
    if (type < start || (type - start) % 72 || (type - start) / 72 >= type_count)
        return false;
    for (unsigned id = (type - start) / 72, depth = 0;
         id && id < type_count && depth < 64; ++depth) {
        if (id == expected) return true;
        id = (AT(uint64_t, types, 72 * id) >> 19) & 0x7ffff;
    }
    return false;
}

static void *owned_field(void *owner, unsigned type, unsigned offset) {
    const uint8_t *table = AT(const uint8_t *, types, 72 * type + 64);
    if (!table) return NULL;
    int base = AT(int32_t, table, -8);
    if (base < 0 || base > 0x4000) return NULL;
    return (uint8_t *)owner + base + offset;
}

static void *graphic_field(void *owner, unsigned type, unsigned offset, unsigned graphic) {
    void **field = owned_field(owner, type, offset);
    return field && is_instance(*field, graphic) ? *field : NULL;
}

enum { Stretch = 1, Contain = 2, Cover = 3, LeftBottom = 2, Center = 4, RightBottom = 8 };

static void adjust(void *ctx, void *node, unsigned scale, unsigned anchor) {
    if (!is_instance(node, TransformObject)) return;
    GAME(SetNumber, 0x218fd8)(ctx, node, scale);
    GAME(SetNumber, 0x219010)(ctx, node, anchor);
    GAME(SetNumber, 0x218f6c)(ctx, node, 1);
}

/* PlayObject::get_Name converts this owned UTF-16 field into a managed string.
 * Reading it here avoids a managed allocation for every node in each scan. */
static const uint16_t *node_name(void *node) {
    return is_instance(node, PlayObject) ? AT(const uint16_t *, node, 0x10) : NULL;
}

static bool has_prefix(const uint16_t *name, const char *prefix) {
    if (!name) return false;
    while (*prefix) {
        if (*name++ != (uint8_t)*prefix++) return false;
    }
    return true;
}

static bool equal_name(const uint16_t *name, const char *text) {
    if (!name) return false;
    while (*name && *name == (uint8_t)*text) {
        ++name;
        ++text;
    }
    return !*name && !*text;
}

static void *child(void *ctx, void *node) {
    return is_instance(node, TransformObject) ? GAME(Getter, 0x1d7360)(ctx, node) : NULL;
}

static void *next(void *ctx, void *node) {
    return is_instance(node, PlayObject) ? GAME(Getter, 0x1d4290)(ctx, node) : NULL;
}

static void *parent(void *ctx, void *node) {
    return is_instance(node, PlayObject) ? GAME(Getter, 0x1ac750)(ctx, node) : NULL;
}

static void *find_child(void *ctx, void *root, const char *name) {
    unsigned limit = 256;
    for (void *node = child(ctx, root); node && limit--; node = next(ctx, node))
        if (equal_name(node_name(node), name)) return node;
    return NULL;
}

static void loading(void *ctx, void *owner) {
    static const struct { const char *name; unsigned scale, anchor; } rules[] = {
        {"pnl_ScrollAnim", Cover, Center}, {"pnl_ScrollAnim_MR", Cover, Center},
        {"pnl_Curtain", Stretch, Center}, {"pnl_Sentence", Contain, LeftBottom},
        {"pnl_LoadingText", Contain, RightBottom}, {"pnl_LoadingMark", Contain, RightBottom},
        {"pnl_LoadingMark_MR", Contain, RightBottom},
    };
    void *root = graphic_field(owner, GuiLoading, 0x68, Panel);
    for (unsigned i = 0; i < sizeof rules / sizeof rules[0]; ++i)
        adjust(ctx, find_child(ctx, root, rules[i].name), rules[i].scale, rules[i].anchor);
}

static void dialog(void *ctx, void *owner) {
    void *buttons = graphic_field(owner, GuiCommonYNInfoWindow, 0x50, Panel);
    adjust(ctx, parent(ctx, buttons), Stretch, Center);
    adjust(ctx, buttons, Contain, Center);
}

static void lobby(void *ctx, void *owner) {
    adjust(ctx, graphic_field(owner, GuiLobbyHudMapWindow, 0xd0, Panel), Stretch, Center);
}

typedef struct { float x, y, z, padding; } Position;
typedef struct { float w, h; } Size;

static void fill_backdrop(void *ctx, void *node, float y) {
    if (!is_instance(node, Rect)) return;
    const Size size = {1920, 1440};
    const Position position = {0, y, AT(float, node, 0xf8), 0};
    GAME(SetValue, 0x21b9f0)(ctx, node, &size);
    GAME(SetValue, 0xda074)(ctx, node, &position);
}

static void quest_map(void *ctx, void *owner) {
    void *root = parent(ctx, graphic_field(owner, GuiQuestMapDetailWindow, 0x98, Panel));
    fill_backdrop(ctx, find_child(ctx, root, "tex_Bg0"), 0);
    fill_backdrop(ctx, find_child(ctx, root, "tex_Bg"), 0);
    void *map = find_child(ctx, root, "pnl_Map");
    adjust(ctx, find_child(ctx, map, "pnl_mask"), Stretch, Center);
}

static void results(void *ctx, void *owner) {
    fill_backdrop(ctx, graphic_field(owner, GuiResultPayOff, 0x88, Rect), -180);
}

static void map_position(void *ctx, void *owner) {
    (void)ctx;
    /* The verified updateMapPos body writes the fresh corner at +0x280
     * during its floor loop, and only enters the loop if +0x27c is positive. */
    if (AT(int32_t, owner, 0x27c) > 0) {
        float *y = &AT(float, owner, 0x284);
        if (__builtin_isfinite(*y)) *y *= 4.0f / 3.0f;
    }
}

typedef struct {
    uint8_t header[0x1c];
    int32_t size;
    void *items[];
} Components;

static bool vm_ready(void *ctx) {
    void *frame = ctx ? AT(void *, ctx, 0x50) : NULL;
    return frame && !AT(void *, frame, 0x18);
}

static Components *find_guis(void *ctx) {
    if (!vm_ready(ctx)) return NULL;
    void **type_slot = AT(void **, game_base, 0x1267fca0);
    void **table = type_slot ? *type_slot : NULL;
    void **scene_manager = AT(void **, game_base, 0x1267fd08);
    if (!scene_manager || !*scene_manager || !table || !table[36046]) return NULL;
    void *scene = GAME(Getter, 0x1c41a8)(ctx, NULL);
    if (!scene) return NULL;
    typedef Components *(*Find)(void *, void *, void *);
    Components *guis = GAME(Find, 0x1c742c)(ctx, scene, table[36046]);
    if (!guis || guis->size < 0 || guis->size > 4096) return NULL;
    return guis;
}

static void retain(void *obj) {
    GAME(void (*)(void *), 0x6b4fdb0)(obj);
}

static void release(void *obj) {
    GAME(void (*)(void *), 0x6b50338)(obj);
}

static void *game_name(void *ctx, void *gui) {
    void *game_object = GAME(Getter, 0x1b398c)(ctx, gui);
    return game_object ? GAME(Getter, 0x1b3ce0)(ctx, game_object) : NULL;
}

static const uint16_t *string_data(void *text) {
    return text ? (const uint16_t *)((uint8_t *)text + 0x14) : NULL;
}

static unsigned apply_intro(void *ctx, void *gui, unsigned pending) {
    if (!pending || !GAME(bool (*)(void *, void *), 0x219678)(ctx, gui)) return 0;
    void *asset = GAME(Getter, 0x219688)(ctx, gui);
    if (!asset) return 0;
    const uint16_t *name = string_data(asset);
    int length = AT(int32_t, asset, 0x10);
    if (length < 1 || length > 512) return 0;
    char path[513];
    for (int i = 0; i < length; ++i) {
        unsigned c = name[i];
        path[i] = c == '\\' ? '/' : c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c < 128 ? c : '?';
    }
    path[length] = 0;
    const char *prefix = "gui/10_event/common/noise_filter";
    for (int i = 0; i < length; ++i) {
        if (i && path[i - 1] != '/') continue;
        const char *a = path + i, *b = prefix;
        while (*b && *a == *b) { ++a; ++b; }
        if (*b) continue;
        unsigned kind = 1;
        if (a[0] == '_' && a[1] == 'm' && a[2] == 'r') { a += 3; kind = 2; }
        if (*a && *a != '.') continue;
        if (!(pending & kind)) return 0;
        void *view = GAME(Getter, 0x1d97ac)(ctx, gui);
        if (!view) return 0;
        adjust(ctx, view, Cover, Center);
        return kind;
    }
    return 0;
}

static unsigned missing_intro;
static const void *intro_owner;

static void intro_tick(void *ctx, void *owner) {
    if (!missing_intro || intro_owner != owner) return;
    Components *guis = find_guis(ctx);
    if (!guis) return;
    retain(guis);
    for (int i = 0; i < guis->size && missing_intro; ++i)
        if (guis->items[i]) missing_intro &= ~apply_intro(ctx, guis->items[i], missing_intro);
    release(guis);
}

static void watch_intro(void *ctx, void *owner, unsigned mask) {
    if (intro_owner != owner) missing_intro = 0;
    intro_owner = owner;
    missing_intro |= mask;
    intro_tick(ctx, owner);
}

static void intro_noise(void *ctx, void *owner) { watch_intro(ctx, owner, 1); }
static void intro_paper(void *ctx, void *owner) { watch_intro(ctx, owner, 2); }

static bool weapon_suffix(const uint16_t *name) {
    if (!name) return false;
    unsigned length = 0;
    while (length < 96 && name[length]) ++length;
    return length >= 5 && length < 96 && equal_name(name + length - 5, "Gauge");
}

static void *hud_panel(void *ctx, void *gui, float *offset) {
    const uint16_t *name = string_data(game_name(ctx, gui));
    const char *panel = NULL;
    if (has_prefix(name, "hud_mapwindow_")) {
        panel = "pnl_MapWindow";
        *offset = 360;
    } else if (equal_name(name, "hud_itemactionslider")) {
        panel = "pnl_ItemActionSlider";
        *offset = 360;
    } else if (equal_name(name, "hud_Sharpness")) {
        panel = "pnl_Sharpness";
        *offset = 60;
    } else if (equal_name(name, "hud_Ham") || weapon_suffix(name)) {
        *offset = 60;
    } else {
        return NULL;
    }
    void *view = GAME(Getter, 0x1d97ac)(ctx, gui);
    void *target = panel ? find_child(ctx, view, panel) : view;
    return is_instance(target, TransformObject) ? target : NULL;
}

enum { HudLimit = 32 };
static struct { void *panel; float offset, last_y; bool applied, seen; } hud[HudLimit];
static unsigned hud_frame;
static bool rescan_hud = true;

static bool almost_same(float a, float b) {
    float delta = a - b;
    return delta > -0.01f && delta < 0.01f;
}

static void offset_panel(void *ctx, unsigned i, float delta) {
    void *panel = hud[i].panel;
    Position pos = {
        AT(float, panel, 0x60), AT(float, panel, 0x64), AT(float, panel, 0x68), 0
    };
    if (!__builtin_isfinite(pos.y)) return;
    pos.y += delta;
    GAME(SetValue, 0xd6520)(ctx, panel, &pos);
    hud[i].last_y = pos.y;
}

static void hud_scan(void *ctx) {
    Components *guis = find_guis(ctx);
    if (!guis) return;
    retain(guis);
    for (unsigned i = 0; i < HudLimit; ++i) hud[i].seen = false;
    for (int i = 0; i < guis->size; ++i) {
        if (!guis->items[i]) continue;
        float offset = 0;
        void *panel = hud_panel(ctx, guis->items[i], &offset);
        if (!panel) continue;
        unsigned free = HudLimit;
        for (unsigned j = 0; j < HudLimit; ++j) {
            if (!hud[j].panel && free == HudLimit) free = j;
            if (hud[j].panel == panel) { free = j; break; }
        }
        if (free == HudLimit) continue;
        if (!hud[free].panel) {
            retain(panel);
            hud[free].panel = panel;
            hud[free].applied = false;
        }
        hud[free].offset = offset;
        hud[free].seen = true;
    }
    release(guis);
    for (unsigned i = 0; i < HudLimit; ++i) {
        if (!hud[i].panel || hud[i].seen) continue;
        if (hud[i].applied && almost_same(AT(float, hud[i].panel, 0x64), hud[i].last_y))
            offset_panel(ctx, i, -hud[i].offset);
        release(hud[i].panel);
        hud[i].panel = NULL;
    }
}

static void hud_tick(void *ctx, void *owner) {
    (void)owner;
    if (!vm_ready(ctx)) return;
    if (rescan_hud || hud_frame++ % 60 == 0) {
        rescan_hud = false;
        hud_scan(ctx);
    }
    for (unsigned i = 0; i < HudLimit; ++i) {
        if (!hud[i].panel) continue;
        if (!hud[i].applied || !almost_same(AT(float, hud[i].panel, 0x64), hud[i].last_y))
            offset_panel(ctx, i, hud[i].offset);
        hud[i].applied = true;
    }
}

static void hud_refresh(void *ctx, void *owner) {
    rescan_hud = true;
    hud_tick(ctx, owner);
    /* A scene prefab can finish attaching after the call returns. */
    rescan_hud = true;
}

#define RUN_BEFORE_BEFORE(op, ctx, self) op(ctx, self)
#define RUN_BEFORE_AFTER(op, ctx, self)
#define RUN_AFTER_BEFORE(op, ctx, self)
#define RUN_AFTER_AFTER(op, ctx, self) op(ctx, self)
#define HOOK(name, offset, receiver, operation, when)                        \
    extern void original_##name(void *, void *, uintptr_t);                   \
    static void hook_##name(void *ctx, void *self, uintptr_t argument) {        \
        /* Identical virtual bodies can be shared by unrelated controllers. */ \
        bool matches = is_instance(self, receiver);                          \
        if (matches && vm_ready(ctx)) { RUN_BEFORE_##when(operation, ctx, self); } \
        original_##name(ctx, self, argument);                                  \
        if (matches && vm_ready(ctx)) { RUN_AFTER_##when(operation, ctx, self); } \
    }
#include "sites.def"
#undef HOOK

/* Peanuts Native's supported game-code mod APIs. See the loader's
 * exlaunch module path and its QueryMemory and MapProcessMemory handling. */
struct MemoryInfo {
    uintptr_t base, length;
    uint32_t type, attributes, permission, ipc, device, reserved;
};
extern uint32_t mod_query(struct MemoryInfo *, uintptr_t);
extern uintptr_t mod_info(uint32_t);
extern uint32_t mod_map(uintptr_t, uint32_t, uintptr_t, size_t);
extern uint32_t mod_unmap(uintptr_t, uint32_t, uintptr_t, size_t);
extern void mod_log(const char *, size_t);
#define LOG(text) mod_log(text, sizeof(text) - 1)

struct Hook {
    uint32_t offset;
    Method target;
    const uint32_t *signature;
};
/* Each original wrapper starts with the four validated original words. */
static const struct Hook hooks[] = {
#define HOOK(name, offset, receiver, operation, when) {offset, hook_##name, (const uint32_t *)original_##name},
#include "sites.def"
#undef HOOK
};

static uintptr_t find_rise(void) {
    struct MemoryInfo region;
    uintptr_t pos = 0;
    for (unsigned i = 0; i < 2048; ++i) {
        if (mod_query(&region, pos)) break;
        if (region.type == 3 && region.permission == 5 && region.length == 0x7d47000 &&
            AT(uint32_t, region.base, 0x6b0f8b8) == 0x52807803 &&
            AT(uint32_t, region.base, 0x6bc9f10) == 0x52807818 &&
            AT(uint32_t, region.base, 0x6b0fa84) == 0x5280b402)
            return region.base;
        uintptr_t next_region = region.base + region.length;
        if (next_region <= pos) break;
        pos = next_region;
    }
    return 0;
}

/* Run before nnMain, while the game's functions are idle. Obtain writable
 * views of just the pages holding the verified entries. Peanuts seals and
 * validates each edit when that view is unmapped. */
void mod_init(void) {
    if (mod_info(18) != 0x0100b04011742000ull) return;
    const uintptr_t main = find_rise();
    if (!main || AT(uint64_t, main, 0xd9c85d8) != 0x0000004700424454ull) {
        LOG("[Nova 4:3] Window profile or original TDB unavailable\n");
        return;
    }
    uintptr_t metadata = main + 0xd9c85d8;
    uintptr_t rows = AT(uintptr_t, metadata, 0x60);
    const uint32_t count = AT(uint32_t, metadata, 0x0c);
    const uintptr_t data_end = main + 0x1277892c;
    /* The game's DT_INIT may have relocated the TDB table before our init. */
    if (rows < data_end - metadata) rows += metadata;
    if (count <= 223082 || count > 0x7ffff || rows < metadata ||
        rows >= data_end || (data_end - rows) / 72 < count) {
        LOG("[Nova 4:3] Could not locate the game type rows\n");
        return;
    }
    const uint32_t process = (uint32_t)mod_info(65001);
    const uintptr_t free = (mod_info(12) + 0x3fff) & ~(uintptr_t)0x3fff;
    const uintptr_t alias = mod_info(2);
    const size_t page = 0x4000;
    struct MemoryInfo region;
    if (!process || !free || free > alias || alias - free < page ||
        mod_query(&region, free) || region.type || region.base + region.length - free < page) {
        LOG("[Nova 4:3] Peanuts code-mod memory view unavailable\n");
        return;
    }
    for (unsigned i = 0; i < sizeof hooks / sizeof hooks[0]; ++i) {
        for (unsigned n = 0; n < 4; ++n) {
            if (AT(uint32_t, main, hooks[i].offset + 4 * n) != hooks[i].signature[n]) {
                LOG("[Nova 4:3] A rewritten GUI entry differs from the expected build\n");
                return;
            }
        }
    }
    game_base = main;
    types = (const uint8_t *)rows;
    type_count = count;
    for (unsigned i = 0; i < sizeof hooks / sizeof hooks[0]; ++i) {
        uintptr_t source = (game_base + hooks[i].offset) & ~(uintptr_t)(page - 1);
        size_t offset = (game_base + hooks[i].offset) - source;
        if (offset + 16 > page || mod_map(free, process, source, page)) {
            LOG("[Nova 4:3] Could not attach one GUI entry\n");
            continue;
        }
        uintptr_t target = (uintptr_t)hooks[i].target;
        AT(uint32_t, free, offset) = 0x58000051;     /* ldr x17, .+8 */
        AT(uint32_t, free, offset + 4) = 0xd61f0220; /* br x17 */
        AT(uint32_t, free, offset + 8) = (uint32_t)target;
        AT(uint32_t, free, offset + 12) = (uint32_t)(target >> 32);
        if (mod_unmap(free, process, source, page)) {
            LOG("[Nova 4:3] Could not close the GUI entry view\n");
            return;
        }
    }
    LOG("[Nova 4:3] Layout hooks initialized\n");
}
