/* Game-shaped content on a 16:9 canvas: see kit_view.h. */
#include "kit_view.h"

#include <stdlib.h>

#include "kit_draw.h"
#include "kit_nc.h"

static UiRect cut(UiRect a, UiRect b)
{
    UiRect r = ui_rect_intersect(a, b);
    return r.w > 0 && r.h > 0 ? r : (UiRect){0, 0, 0, 0};
}

UiRect kit_view(Canvas *c, UiRect clip, UiRect area, KitFit fit, int anchor, int w, int h, KitViewDraw draw,
                void *user)
{
    UiRect none = {0, 0, 0, 0};
    if (!c || !draw || w <= 0 || h <= 0 || w > UI_W || h > UI_H || area.w <= 0 || area.h <= 0)
        return none;
    UiRect box = kit_fit(w, h, area, fit, anchor);
    UiRect bound = cut(cut(clip, area), (UiRect){0, 0, UI_W, UI_H});
    if (box.w <= 0 || box.h <= 0)
        return none;
    if (box.w == w && box.h == h && box.x >= 0 && box.y >= 0 && box.x <= UI_W - w && box.y <= UI_H - h) {
        /* 1:1 and wholly on the canvas: draw in place */
        UiRect screen = cut(bound, box);
        if (screen.w > 0)
            draw(c, screen, box.x, box.y, user);
        return box;
    }
    Canvas *scratch = malloc(sizeof *scratch);
    if (!scratch)
        return none;
    canvas_clear(scratch, 0);
    UiRect screen = {(UI_W - w) / 2, (UI_H - h) / 2, w, h};
    draw(scratch, screen, screen.x, screen.y, user);
    KitBitmap grab;
    if (kit_bitmap_grab(&grab, scratch, screen) == 0) {
        kit_blit(c, bound, box, &grab.img, (UiRect){0, 0, w, h}, kit_paint());
        kit_bitmap_free(&grab);
    } else
        box = none;
    free(scratch);
    return box;
}

typedef struct {
    const KitDisplay *d;
    int tick;
    const KitDisplayDraw *opt;
} DisplayView;

static void draw_display(Canvas *c, UiRect clip, int x, int y, void *user)
{
    const DisplayView *v = user;
    const KitDisplayInfo *info = kit_display_info(v->d->info);
    int ox = KIT_DS_W / 2, oy = KIT_DS_H / 2;
    if (info && info->has_origin)
        ox = info->origin_x, oy = info->origin_y;
    kit_display_draw(c, clip, x + ox, y + oy, v->d, v->tick, v->opt);
}

UiRect kit_view_display(Canvas *c, UiRect clip, UiRect area, KitFit fit, int anchor, const KitDisplay *d, int tick,
                        const KitDisplayDraw *opt)
{
    if (!d)
        return (UiRect){0, 0, 0, 0};
    DisplayView v = {d, tick, opt};
    return kit_view(c, clip, area, fit, anchor, KIT_DS_W, KIT_DS_H, draw_display, &v);
}

static void draw_scene(Canvas *c, UiRect clip, int x, int y, void *user)
{
    kit_nc_scene_draw(c, clip, *(const int *)user, x, y);
}

UiRect kit_view_scene(Canvas *c, UiRect clip, UiRect area, KitFit fit, int anchor, int scene)
{
    if (scene < 0 || scene >= kit_nc_scene_count())
        return (UiRect){0, 0, 0, 0};
    return kit_view(c, clip, area, fit, anchor, KIT_DS_W, KIT_DS_H, draw_scene, &scene);
}

typedef struct {
    KitLayout *l;
    const KitLayoutDraw *options;
} LayoutView;

static void draw_layout(Canvas *c, UiRect clip, int x, int y, void *user)
{
    const LayoutView *v = user;
    kit_layout_draw(c, clip, x, y, v->l, v->options);
}

UiRect kit_view_layout(Canvas *c, UiRect clip, UiRect area, KitFit fit, int anchor, KitLayout *l,
                       const KitLayoutDraw *options)
{
    if (!l)
        return (UiRect){0, 0, 0, 0};
    LayoutView v = {l, options};
    return kit_view(c, clip, area, fit, anchor, KIT_DS_W, KIT_DS_H, draw_layout, &v);
}
