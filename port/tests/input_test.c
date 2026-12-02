/* One-screen input mapping and injection (port/ui/input.c). */
#include <stdio.h>

#include "input.h"

static int failures;
#define CHECK(cond) do { if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

int main(void)
{
    float x, y;
    UiFit fit = ui_fit(1280, 720);
    CHECK(ui_window_to_canvas(fit, 2, 2, &x, &y) && x == 1 && y == 1);
    /* a Retina window: 1280x720 points, 2560x1440 pixels; callers pass pixels */
    fit = ui_fit(2560, 1440);
    CHECK(fit.scale == 4);
    CHECK(ui_window_to_canvas(fit, 640 * 2, 360 * 2, &x, &y) && x == 320 && y == 180);
    /* letterboxed: outside the canvas area */
    fit = ui_fit(1440, 900);
    CHECK(!ui_window_to_canvas(fit, 10, 10, &x, &y));
    CHECK(ui_window_to_canvas(fit, 80, 90, &x, &y) && x == 0 && y == 0);

    /* a button press holds, then releases for one frame */
    ui_input_scene(7);
    ui_inject_buttons(1, 2);
    UiInjection i = ui_input_take(7);
    CHECK(i.active && i.keys == 1);
    i = ui_input_take(7);
    CHECK(i.active && i.keys == 1);
    i = ui_input_take(7);
    CHECK(i.active && i.keys == 0);
    i = ui_input_take(7);
    CHECK(!i.active && !ui_input_pending());

    /* a tap queued in one scene is cancelled when the scene changes */
    ui_inject_touch(40, 50, 2);
    i = ui_input_take(8);
    CHECK(!i.active && !ui_input_pending());

    /* a tap delivers touch at DS coordinates */
    ui_input_scene(8);
    ui_inject_touch(40, 50, 1);
    i = ui_input_take(8);
    CHECK(i.active && i.touching && i.x == 40 && i.y == 50);
    i = ui_input_take(8);
    CHECK(i.active && !i.touching);
    printf("input_test: %s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
