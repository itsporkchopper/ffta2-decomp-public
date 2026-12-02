#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "layout.h"

static int contains(ViewRect r, int width, int height)
{
    return r.x >= 0 && r.y >= 0 && r.w > 0 && r.h > 0 &&
           r.x + r.w <= width && r.y + r.h <= height;
}

static int disjoint(ViewRect a, ViewRect b)
{
    return a.x + a.w <= b.x || b.x + b.w <= a.x || a.y + a.h <= b.y || b.y + b.h <= a.y;
}

static void check_submitted_touch_layout(void)
{
    ScreenLayout layout = screen_layout_make(LAYOUT_STACKED, 0);
    ScreenPresentation presented = screen_presentation_make(&layout, 320, 480, 0);
    layout = screen_layout_make(LAYOUT_MENU, 0);
    int x, y;
    assert(screen_presentation_touch(&presented, 320, 480, 160, 360, &x, &y));
    assert(x == 128 && y == 96);
    assert(!screen_presentation_touch(&presented, 320, 480, NAN, 360, &x, &y));
    assert(!screen_presentation_touch(&presented, 320, 480, 160, NAN, &x, &y));
    assert(!screen_presentation_touch(&presented, 640, 960, 320, 720, &x, &y));
    assert(!screen_presentation_touch(&(ScreenPresentation){0}, 320, 480, 160, 360, &x, &y));

    presented = screen_presentation_make(&layout, 640, 960, 0);
    ViewRect bottom = screen_layout_panel(&presented.layout, presented.area, 1);
    assert(screen_presentation_touch(&presented, 640, 960,
                                     bottom.x + bottom.w / 2.0f, bottom.y + bottom.h / 2.0f, &x, &y));
    assert(x == 128 && y == 96);
    assert(!screen_presentation_touch(&presented, 320, 480, 160, 360, &x, &y));
}

static void check_wide_touch_crop(void)
{
    ScreenLayout layout = screen_layout_make(LAYOUT_BATTLE_WIDE, 1);
    /* Sample positions on either side of the crop in a 1024-pixel panel. */
    const float inside[] = {129, 128, 128.25f, 128.5f};
    const float outside[] = {128.5f, 127.5f, 127.75f, 128};
    const int widths[] = {1280, 1001};
    for (unsigned int i = 0; i < sizeof widths / sizeof widths[0]; ++i) {
        int width = widths[i], height = 720;
        for (unsigned int scale = 1; scale <= sizeof inside / sizeof inside[0]; ++scale) {
            ScreenPresentation presented = screen_presentation_make(&layout, width, height, scale);
            ViewRect panel = screen_layout_panel(&layout, presented.area, 1);
            float ratio = panel.w / 1024.0f, mid_y = panel.y + panel.h / 2.0f;
            float inside_left = inside[scale - 1] * ratio;
            float outside_left = outside[scale - 1] * ratio;
            int x, y;
            assert(!screen_presentation_touch(&presented, width, height, panel.x + outside_left, mid_y, &x, &y));
            assert(!screen_presentation_touch(&presented, width, height, panel.x + panel.w - outside_left, mid_y, &x, &y));
            assert(screen_presentation_touch(&presented, width, height, panel.x + inside_left, mid_y, &x, &y));
            assert(x == 0 && y == 96);
            assert(screen_presentation_touch(&presented, width, height, panel.x + panel.w - inside_left, mid_y, &x, &y));
            assert(x == 255 && y == 96);
        }
    }
}

static void check_small_stacked_drawables(void)
{
    ScreenLayout layout = screen_layout_make(LAYOUT_STACKED, 0);
    const int sizes[][2] = {{3, 5}, {4, 5}, {3, 6}, {0, 6}, {4, 0}};
    for (unsigned int i = 0; i < sizeof sizes / sizeof sizes[0]; ++i) {
        int width = sizes[i][0], height = sizes[i][1];
        ScreenPresentation presented = screen_presentation_make(&layout, width, height, 0);
        assert(presented.area.w == 0 && presented.area.h == 0);
        int x, y;
        assert(!screen_presentation_touch(&presented, width, height, width / 2.0f, height / 2.0f, &x, &y));
    }
    ViewRect area = screen_layout_fit(&layout, 4, 6);
    ViewRect top = screen_layout_panel(&layout, area, 0);
    ViewRect bottom = screen_layout_panel(&layout, area, 1);
    assert(top.w == 4 && top.h == 3 && bottom.w == 4 && bottom.h == 3);
    assert(top.y == 0 && bottom.y == 3);
}

int main(void)
{
    check_submitted_touch_layout();
    check_small_stacked_drawables();
    check_wide_touch_crop();
    for (int kind = LAYOUT_STACKED; kind <= LAYOUT_UNKNOWN; kind++) {
        for (int primary = 0; primary < 2; primary++) {
            ScreenLayout layout = screen_layout_make((LayoutKind)kind, primary);
            if (kind != LAYOUT_STACKED)
                assert(layout.width * 9 == layout.height * 16);
            ScreenPresentation presented = screen_presentation_make(&layout, 1600, 1000, 3);
            ViewRect area = presented.area;
            ViewRect top = screen_layout_panel(&layout, area, 0);
            ViewRect bottom = screen_layout_panel(&layout, area, 1);
            assert(contains(top, 1600, 1000) && contains(bottom, 1600, 1000));
            assert(disjoint(top, bottom));
            if (kind == LAYOUT_STACKED) {
                assert(top.x == bottom.x && top.y + top.h == bottom.y);
                assert(top.w == bottom.w && top.h == bottom.h);
                assert(top.w * 3 == top.h * 4);
            }
            int x, y;
            assert(screen_presentation_touch(&presented, 1600, 1000, bottom.x + bottom.w / 2.0f,
                                             bottom.y + bottom.h / 2.0f, &x, &y));
            assert(x == 128 && y == 96);
            assert(!screen_presentation_touch(&presented, 1600, 1000, top.x + top.w / 2.0f,
                                              top.y + top.h / 2.0f, &x, &y));
            assert(!screen_presentation_touch(&presented, 1600, 1000, bottom.x + bottom.w,
                                              bottom.y + bottom.h / 2.0f, &x, &y));
            if (kind == LAYOUT_BATTLE_WIDE) {
                ViewRect world = primary ? bottom : top;
                assert(world.w == 1024 && world.h == 576);
                if (primary) {
                    assert(!screen_presentation_touch(&presented, 1600, 1000, bottom.x + 127, bottom.y + 100, &x, &y));
                    assert(screen_presentation_touch(&presented, 1600, 1000, bottom.x + 128, bottom.y + 100, &x, &y));
                    assert(x == 0 && y == 33);
                }
            }
            if (kind == LAYOUT_DUAL_SCREEN_EFFECT)
                assert(top.x == bottom.x && top.w == bottom.w && top.y + top.h == bottom.y);
        }
    }
    puts("Layout rectangles and touch mapping pass");
}
