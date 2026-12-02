/* Read the presented scene on the native event thread. */
#include "layout.h"

#include <stdint.h>
#include <stdio.h>

#include "gpu2d.h"
#include "window.h"

enum {
    CURRENT_SCENE = 0x02126160, SCENE_SUBMODE = 0x0212615c, REQUESTED_SCENE = 0x0212615e,
    LOADED_OVERLAY = 0x0211c114, EVENT_MODE = 0x0212ee26, EVENT_QUEUE = 0x0212ef06,
    TITLE_READY = 0x02132e50, NAME_WINDOW = 0x021375c8,
    WORLD_MAP = 0x0213f0a0, CURRENT_WINDOW = 0x021299f0,
    BATTLE_FLAGS = 0x02129aa0, MAP_CURSOR = 0x0212f014, BATTLE_CHOICES = 0x021310fc, BATTLE_CONTROL = 0x02129a74,
    BATTLE_GROWTH = 0x02131ce8, BATTLE_UNIT_PRESENTATION = 0x02131b50, MAP_RESULT = 0x02131ce4,
    DUAL_SCREEN_ENABLED = 0x02131bd0, FRAME_COUNTER = 0x02126000,
};

static uint32_t read32(unsigned int address) { return *(const uint32_t *)window_host(address, 4); }
static uint16_t read16(unsigned int address) { return *(const uint16_t *)window_host(address, 2); }
static uint8_t read8(unsigned int address) { return *(const uint8_t *)window_host(address, 1); }

static int in_main_ram(uint32_t address, unsigned int offset)
{
    return address >= 0x02000000 && address <= 0x02400000 - 4 - offset;
}

typedef struct {
    unsigned int scene, submode, requested, overlay, event_mode, event_queue;
} SceneView;

static SceneView read_scene(void)
{
    return (SceneView){
        read16(CURRENT_SCENE), read16(SCENE_SUBMODE), read16(REQUESTED_SCENE),
        read32(LOADED_OVERLAY), read8(EVENT_MODE), read8(EVENT_QUEUE),
    };
}

static int active_list(void)
{
    uint32_t window = read32(CURRENT_WINDOW);
    return in_main_ram(window, 0x270) && read32(window + 0xc) == 2 &&
        (read32(window + 0x270) & 0x14) == 0x14;
}

static LayoutKind map_layout(SceneView scene)
{
    if (scene.overlay != 3)
        return LAYOUT_LOADING;
    uint32_t map = read32(WORLD_MAP);
    if (!in_main_ram(map, 0x839c))
        return LAYOUT_LOADING;
    uint32_t button = read32(map + 0x174);
    int button_visible = in_main_ram(button, 0x78) && (read32(button + 0x78) & 4);
    if (read32(MAP_RESULT))
        return LAYOUT_RESULTS;
    if (!button_visible && active_list())
        return LAYOUT_MENU;
    if (!button_visible && scene.event_queue)
        return LAYOUT_EVENT;
    return read32(map + 0x839c) ? LAYOUT_AREA : LAYOUT_WORLD;
}

static int battle_input(void)
{
    uint32_t choices = read32(BATTLE_CHOICES);
    if (in_main_ram(choices, 0x7e0) && (read32(choices + 0x7e0) & 0x8000))
        return 1;
    uint8_t mode = read8(MAP_CURSOR);
    return (mode == 1 || mode == 4) && !read8(MAP_CURSOR + 3) && read8(MAP_CURSOR + 4);
}

static int in_battle(SceneView scene)
{
    /* Battle intro sets these bits. The next event runtime clears
     * them even if the battle control is still alive during the fade. */
    return scene.scene == 2 && scene.submode == 0 && read32(BATTLE_CONTROL) &&
        ((read32(BATTLE_FLAGS) & 0x1800) || scene.event_mode == 2 || battle_input());
}

int screen_layout_battle_active(void)
{
    return !read32(DUAL_SCREEN_ENABLED) && in_battle(read_scene());
}

static LayoutKind event_layout(SceneView scene)
{
    if (scene.submode == 4)
        return LAYOUT_QUEST_LIST;
    if (read32(DUAL_SCREEN_ENABLED))
        return LAYOUT_DUAL_SCREEN_EFFECT;
    if (scene.event_mode == 7 || scene.event_mode == 10 || scene.event_mode == 13 ||
        read32(BATTLE_GROWTH) || read32(BATTLE_UNIT_PRESENTATION))
        return LAYOUT_RESULTS;
    if (in_battle(scene))
        return LAYOUT_BATTLE;
    return LAYOUT_EVENT;
}

static LayoutKind identify(SceneView scene)
{
    if (scene.overlay == 12 && read32(NAME_WINDOW))
        return LAYOUT_NAME;
    switch (scene.scene) {
    case 0: return LAYOUT_BOOT;
    case 1: return LAYOUT_LOADING;
    case 2: return event_layout(scene);
    case 3: return LAYOUT_MENU;
    case 4: return map_layout(scene);
    case 5: return LAYOUT_AUCTION;
    case 6: return LAYOUT_MINI_MAP;
    case 7: return LAYOUT_EVENT;
    case 8: return LAYOUT_SAVE;
    case 9: return read8(TITLE_READY) ? LAYOUT_TITLE : LAYOUT_BOOT;
    case 10: return LAYOUT_CREDITS;
    default: return scene.requested != 0xffff && (scene.requested & 0x8000)
        ? LAYOUT_LOADING : LAYOUT_UNKNOWN;
    }
}

static const char *const names[] = {
    [LAYOUT_STACKED] = "DS stacked", [LAYOUT_BOOT] = "boot", [LAYOUT_TITLE] = "title",
    [LAYOUT_NAME] = "name entry", [LAYOUT_EVENT] = "event", [LAYOUT_BATTLE] = "battle",
    [LAYOUT_RESULTS] = "results", [LAYOUT_WORLD] = "world map", [LAYOUT_AREA] = "area map",
    [LAYOUT_MENU] = "menu", [LAYOUT_SAVE] = "save", [LAYOUT_QUEST_LIST] = "quest list",
    [LAYOUT_DUAL_SCREEN_EFFECT] = "dual-screen effect", [LAYOUT_LOADING] = "loading",
    [LAYOUT_AUCTION] = "auction", [LAYOUT_MINI_MAP] = "mini map", [LAYOUT_CREDITS] = "credits",
    [LAYOUT_UNKNOWN] = "unknown",
};

static int primary_screen(LayoutKind kind)
{
    switch (kind) {
    case LAYOUT_EVENT: case LAYOUT_BATTLE: case LAYOUT_RESULTS:
    case LAYOUT_WORLD: case LAYOUT_AREA: case LAYOUT_CREDITS:
        return gpu2d_top_engine() != 0; /* engine A carries the main view */
    default: return 1;
    }
}

ScreenLayout screen_layout_current(int one_screen)
{
    static int reported_unknown;
    LayoutKind kind = LAYOUT_STACKED;
    if (one_screen) {
        SceneView scene = read_scene();
        kind = identify(scene);
        if (kind == LAYOUT_UNKNOWN && !reported_unknown)
            fprintf(stderr, "display: no one-screen layout for scene %u mode %u overlay %u\n",
                    scene.scene, scene.submode, scene.overlay);
        reported_unknown = kind == LAYOUT_UNKNOWN;
    }
    return screen_layout_make(kind, primary_screen(kind));
}

LayoutKind screen_layout_identify(void)
{
    return identify(read_scene());
}

int screen_layout_check(unsigned long long physical_frame)
{
    static LayoutKind last = LAYOUT_UNKNOWN;
    SceneView scene = read_scene();
    LayoutKind found = identify(scene);
    if (found != last || physical_frame == 0 || found == LAYOUT_UNKNOWN) {
        fprintf(stderr, "layout %llu game %u: %s (scene %u mode %u overlay %u event %u queue %u)\n",
                physical_frame, read32(FRAME_COUNTER), names[found], scene.scene, scene.submode,
                scene.overlay, scene.event_mode, scene.event_queue);
        last = found;
    }
    return found != LAYOUT_UNKNOWN;
}
