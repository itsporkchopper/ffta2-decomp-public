#include "battle_wide.h"

#include <stdint.h>

#include "gpu3d.h"
#include "window.h"

/* The native routes keep the DS matrices and the stock display-capture path. */
extern void (*khdays_route_Graphics_DrawFadeOverlay)(int);
extern void (*khdays_route_Graphics_DrawFullscreenOverlay)(void);
extern void (*khdays_route_Map_DrawTask)(void);
extern void (*khdays_route_Map_DrawScreenLayersTask)(void);
extern void (*khdays_route_Battle_DrawTask)(void);
extern void (*khdays_route_MapCursor_DrawGlobal)(void);
extern void (*khdays_route_UnitActor_DrawStatusIcons)(void);
extern void (*khdays_route_Scene3D_DrawBackdropGradient)(uint32_t);
extern int (*khdays_route_Map_IntersectsViewportRectangle)(uint32_t, uint32_t);
extern void (*khdays_route_Graphics_AppendCommandRecord)(uint32_t, uint32_t, uint32_t);
extern void (*khdays_route_Graphics_AppendTypedCommandRecord)(uint32_t, uint32_t, uint32_t, int);
extern void (*khdays_route_Scene_DrawUiTask)(void);
extern void (*khdays_route_UiObj_RenderOrthographicRootTreesTask)(void);

extern void khdays_impl_Graphics_DrawFadeOverlay(int);
extern void khdays_impl_Graphics_DrawFullscreenOverlay(void);
extern void khdays_impl_Map_DrawTask(void);
extern void khdays_impl_Map_DrawScreenLayersTask(void);
extern void khdays_impl_Battle_DrawTask(void);
extern void khdays_impl_MapCursor_DrawGlobal(void);
extern void khdays_impl_UnitActor_DrawStatusIcons(void);
extern void khdays_impl_Scene3D_DrawBackdropGradient(uint32_t);
extern int khdays_impl_Map_IntersectsViewportRectangle(uint32_t, uint32_t);
extern void khdays_impl_Graphics_AppendCommandRecord(uint32_t, uint32_t, uint32_t);
extern void khdays_impl_Graphics_AppendTypedCommandRecord(uint32_t, uint32_t, uint32_t, int);
extern void khdays_impl_Scene_DrawUiTask(void);
extern void khdays_impl_UiObj_RenderOrthographicRootTreesTask(void);
extern int Map_HasActiveRectangleCutouts(void);

static void draw_world(void (*draw)(void))
{
    BattleGeometry previous = battle_wide_set_scope(BATTLE_WORLD);
    draw();
    battle_wide_set_scope(previous);
}

static void draw_map(void) { draw_world(khdays_impl_Map_DrawTask); }
static void draw_environment(void)
{
    BattleGeometry previous = battle_wide_set_scope(BATTLE_WORLD);
    if (battle_wide_active() && !Map_HasActiveRectangleCutouts())
        gpu3d_draw_environment(khdays_impl_Map_DrawScreenLayersTask);
    else
        khdays_impl_Map_DrawScreenLayersTask();
    battle_wide_set_scope(previous);
}
static void draw_units(void) { draw_world(khdays_impl_Battle_DrawTask); }
static void draw_cursor(void) { draw_world(khdays_impl_MapCursor_DrawGlobal); }
static void draw_status(void) { draw_world(khdays_impl_UnitActor_DrawStatusIcons); }

/* The UI layer: overlays and status icons inside it keep their own scopes. */
static void draw_ui(void (*draw)(void))
{
    BattleGeometry previous = battle_wide_set_scope(BATTLE_UI);
    draw();
    battle_wide_set_scope(previous);
}

static void draw_scene_ui(void) { draw_ui(khdays_impl_Scene_DrawUiTask); }
static void draw_ortho_ui(void) { draw_ui(khdays_impl_UiObj_RenderOrthographicRootTreesTask); }

static void draw_backdrop(uint32_t context)
{
    BattleGeometry previous = battle_wide_set_scope(
        Map_HasActiveRectangleCutouts() ? BATTLE_WORLD : BATTLE_BACKDROP);
    khdays_impl_Scene3D_DrawBackdropGradient(context);
    battle_wide_set_scope(previous);
}

static void draw_fade(int view)
{
    BattleGeometry previous = battle_wide_set_scope(BATTLE_OVERLAY);
    khdays_impl_Graphics_DrawFadeOverlay(view);
    battle_wide_set_scope(previous);
}

static void draw_overlay(void)
{
    BattleGeometry previous = battle_wide_set_scope(BATTLE_OVERLAY);
    khdays_impl_Graphics_DrawFullscreenOverlay();
    battle_wide_set_scope(previous);
}

static int intersects_view(uint32_t view_address, uint32_t bounds_address)
{
    int stock = khdays_impl_Map_IntersectsViewportRectangle(view_address, bounds_address);
    if (stock || !battle_wide_active() || !battle_wide_widens_culling())
        return stock;
    const int16_t *view = window_host(view_address, 8);
    const int16_t *bounds = window_host(bounds_address, 8);
    int x = view[0] - view[2], y = view[1] - view[3];
    if (bounds[3] <= y || bounds[1] >= y + 192)
        return 0;

    /* The map projection spans 256 pixels at a zoom of 0x1000.
     * Add a sixth on each side, rounded outward to retain edge quads. */
    uint32_t map = *(const uint32_t *)window_host(0x0212eea8, 4);
    int zoom = map ? *(const int32_t *)window_host(map + 0x30, 4) : 0;
    int width = zoom > 0 ? 0x100000 / zoom : 256;
    int margin = (width + 5) / 6;
    if (bounds[2] <= x - margin || bounds[0] >= x + width + margin)
        return 0;
    battle_wide_admit_tile();
    return 1;
}

static void append_command(uint32_t address, uint32_t size, uint32_t depth)
{
    battle_wide_tag_command(address);
    khdays_impl_Graphics_AppendCommandRecord(address, size, depth);
}

static void append_typed_command(uint32_t address, uint32_t size, uint32_t depth, int layer)
{
    battle_wide_tag_command(address);
    khdays_impl_Graphics_AppendTypedCommandRecord(address, size, depth, layer);
}

void battle_wide_install(void)
{
    khdays_route_Graphics_DrawFadeOverlay = draw_fade;
    khdays_route_Graphics_DrawFullscreenOverlay = draw_overlay;
    khdays_route_Map_IntersectsViewportRectangle = intersects_view;
    khdays_route_Map_DrawTask = draw_map;
    khdays_route_Map_DrawScreenLayersTask = draw_environment;
    khdays_route_Battle_DrawTask = draw_units;
    khdays_route_MapCursor_DrawGlobal = draw_cursor;
    khdays_route_UnitActor_DrawStatusIcons = draw_status;
    khdays_route_Scene3D_DrawBackdropGradient = draw_backdrop;
    khdays_route_Graphics_AppendCommandRecord = append_command;
    khdays_route_Graphics_AppendTypedCommandRecord = append_typed_command;
    khdays_route_Scene_DrawUiTask = draw_scene_ui;
    khdays_route_UiObj_RenderOrthographicRootTreesTask = draw_ortho_ui;
}

