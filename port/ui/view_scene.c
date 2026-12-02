/* Pass-through: a scene with a 3D map that no designed view claims (a
 * battle banner, a law card, a menu not designed yet) keeps the one-screen
 * geometry: the widened scene full-bleed with the game's own UI layer left
 * in it, instead of switching to the stock two-panel layout. Counted as
 * fallback (ui_report). Registered last. */
#include "gpu3d_raster.h"
#include "input.h"
#include "view.h"

static int match(const SceneState *scene)
{
    return scene_map_loaded(scene);
}

static void build(const SceneState *scene, Canvas *canvas, ViewFrame *frame)
{
    (void)scene;
    (void)canvas;
    frame->backdrop_3d = 1;
    frame->keep_2d = 1;
    frame->keep_ui = 1;
    frame->backdrop = UI_RGBA(8, 8, 12, 255);
}

/* A click on the picture is a tap at the DS pixel under it when engine A
 * (the widened one) is the touch screen: the wide render is the canvas at
 * RASTER_WIDE_WIDTH / UI_W, its DS columns start at the margin, three
 * render pixels per DS pixel (gpu3d_raster.h). */
static int input(const SceneState *scene, const UiEvent *event)
{
    if (event->kind != UI_POINTER_DOWN || scene->top_engine == 0)
        return 0;
    float wx = event->x * RASTER_WIDE_WIDTH / UI_W, wy = event->y * RASTER_WIDE_HEIGHT / UI_H;
    int x = (int)((wx - (RASTER_WIDE_WIDTH - 256 * RASTER_WIDE_SCALE) / 2) / RASTER_WIDE_SCALE);
    int y = (int)(wy / RASTER_WIDE_SCALE);
    if (x < 0 || x >= 256 || y < 0 || y >= 192)
        return 0;
    ui_inject_touch(x, y, 4);
    return 1;
}

const View view_scene = {"scene", match, build, input, 1};
