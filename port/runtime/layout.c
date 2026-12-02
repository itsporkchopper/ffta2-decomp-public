#include "layout.h"
#include "gpu3d_raster.h"

static const struct {
    ViewRect main, other;
} panels[] = {
    [LAYOUT_BOOT]     = {{64, 72, 768, 576}, {896, 252, 320, 240}},
    [LAYOUT_TITLE]    = {{48, 72, 768, 576}, {848, 192, 384, 288}},
    [LAYOUT_NAME]     = {{48, 72, 768, 576}, {848, 216, 384, 288}},
    [LAYOUT_EVENT]    = {{48, 72, 768, 576}, {848, 128, 384, 288}},
    [LAYOUT_BATTLE]   = {{40, 72, 768, 576}, {848, 216, 384, 288}},
    [LAYOUT_RESULTS]  = {{64, 120, 640, 480}, {736, 168, 512, 384}},
    [LAYOUT_WORLD]    = {{40, 72, 768, 576}, {848, 128, 384, 288}},
    [LAYOUT_AREA]     = {{40, 72, 768, 576}, {848, 168, 384, 288}},
    [LAYOUT_MENU]     = {{672, 168, 512, 384}, {96, 168, 512, 384}},
    [LAYOUT_SAVE]     = {{704, 168, 512, 384}, {64, 168, 512, 384}},
    [LAYOUT_QUEST_LIST] = {{64, 120, 640, 480}, {736, 168, 512, 384}},
    [LAYOUT_AUCTION]  = {{672, 168, 512, 384}, {96, 168, 512, 384}},
    [LAYOUT_MINI_MAP] = {{72, 72, 768, 576}, {888, 252, 320, 240}},
    [LAYOUT_CREDITS]  = {{64, 72, 768, 576}, {896, 252, 320, 240}},
    [LAYOUT_LOADING]  = {{64, 72, 768, 576}, {896, 252, 320, 240}},
    [LAYOUT_BATTLE_WIDE] = {{0, 72, 1024, 576}, {1024, 264, 256, 192}},
    [LAYOUT_UNKNOWN]  = {{672, 168, 512, 384}, {96, 168, 512, 384}},
};

ScreenLayout screen_layout_make(LayoutKind kind, int primary_screen)
{
    if (kind == LAYOUT_STACKED)
        return (ScreenLayout){kind, 256, 384, {{0, 0, 256, 192}, {0, 192, 256, 192}}};
    if (kind == LAYOUT_DUAL_SCREEN_EFFECT)
        return (ScreenLayout){kind, 1280, 720, {{400, 0, 480, 360}, {400, 360, 480, 360}}};
    ScreenLayout result = {.kind = kind, .width = 1280, .height = 720};
    result.screen[primary_screen] = panels[kind].main;
    result.screen[1 - primary_screen] = panels[kind].other;
    return result;
}

ViewRect screen_layout_fit(const ScreenLayout *layout, int width, int height)
{
    if (width <= 0 || height <= 0)
        return (ViewRect){0};
    int w = width, h = height;
    if (layout->kind == LAYOUT_BATTLE_WIDE && width >= layout->width && height >= layout->height) {
        int scale = width / layout->width;
        if (height / layout->height < scale)
            scale = height / layout->height;
        w = layout->width * scale;
        h = layout->height * scale;
    } else if (width * layout->height > height * layout->width)
        w = height * layout->width / layout->height;
    else
        h = width * layout->height / layout->width;
    if (layout->kind == LAYOUT_STACKED) {
        /* Two 4:3 panels need exact multiples of four by six pixels. */
        int units = w / 4;
        if (h / 6 < units)
            units = h / 6;
        if (!units)
            return (ViewRect){0};
        w = units * 4;
        h = units * 6;
    }
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    return (ViewRect){(width - w) / 2, (height - h) / 2, w, h};
}

ViewRect screen_layout_panel(const ScreenLayout *layout, ViewRect area, int screen)
{
    ViewRect panel = layout->screen[screen];
    int left = panel.x * area.w / layout->width, top = panel.y * area.h / layout->height;
    int right = (panel.x + panel.w) * area.w / layout->width;
    int bottom = (panel.y + panel.h) * area.h / layout->height;
    return (ViewRect){area.x + left, area.y + top, right - left, bottom - top};
}

ScreenPresentation screen_presentation_make(const ScreenLayout *layout, int width, int height,
                                             unsigned int wide_scale)
{
    return (ScreenPresentation){
        .layout = *layout,
        .area = screen_layout_fit(layout, width, height),
        .width = width,
        .height = height,
        .wide_scale = wide_scale,
    };
}

static int touch_uses_wide_crop(const ScreenPresentation *presentation)
{
    return presentation->layout.kind == LAYOUT_BATTLE_WIDE &&
           presentation->layout.screen[1].w == RASTER_WIDE_WIDTH;
}

int screen_presentation_same_touch(const ScreenPresentation *a, const ScreenPresentation *b)
{
    if (a->width <= 0 || a->height <= 0 || a->width != b->width || a->height != b->height)
        return 0;
    int wide = touch_uses_wide_crop(a);
    if (wide != touch_uses_wide_crop(b) || (wide && a->wide_scale != b->wide_scale))
        return 0;
    ViewRect old = screen_layout_panel(&a->layout, a->area, 1);
    ViewRect next = screen_layout_panel(&b->layout, b->area, 1);
    return old.w > 0 && old.h > 0 && old.x == next.x && old.y == next.y &&
           old.w == next.w && old.h == next.h;
}

int screen_presentation_touch(const ScreenPresentation *presentation, int width, int height,
                              float x, float y, int *tx, int *ty)
{
    if (width <= 0 || height <= 0 || width != presentation->width || height != presentation->height)
        return 0;
    const ScreenLayout *layout = &presentation->layout;
    ViewRect bottom = screen_layout_panel(layout, presentation->area, 1);
    double local_x = (double)x - bottom.x, local_y = (double)y - bottom.y;
    if (!(local_x >= 0 && local_x < bottom.w && local_y >= 0 && local_y < bottom.h))
        return 0;

    double touch_x = local_x * RASTER_WIDTH / bottom.w;
    if (touch_uses_wide_crop(presentation)) {
        unsigned int scale = presentation->wide_scale;
        if (scale < 1 || scale > RASTER_MAX_SCALE)
            return 0;
        unsigned int raster_width = raster_wide_width(scale);
        unsigned int left_margin = (raster_width - RASTER_WIDTH * scale) / 2;
        /* Map through the submitted texture's centered DS strip. */
        touch_x = (local_x * raster_width / bottom.w - left_margin) / scale;
        if (touch_x < 0 || touch_x >= RASTER_WIDTH)
            return 0;
    }
    *tx = (int)touch_x;
    *ty = (int)(local_y * RASTER_HEIGHT / bottom.h);
    return 1;
}
