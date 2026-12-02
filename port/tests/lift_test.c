/* Layer lifting (port/ui/lift.c) on a synthetic frame. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lift.h"

static int failures;
#define CHECK(cond) do { if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

static ComposeFrame frame;
static Canvas canvas;

int main(void)
{
    /* BG1 opaque red on the left half (priority 0), BG3 opaque blue everywhere (priority 3). */
    for (int y = 0; y < COMPOSE_HEIGHT; y++) {
        frame.scanlines[1][y] = (ComposeLine){.display = COMPOSE_BGOBJ, .priority = 3u << 6, .backdrop = 0};
        for (int x = 0; x < COMPOSE_WIDTH; x++) {
            unsigned int bg1 = x < 128 ? 0x8000 | 0x001f : 0;
            frame.pixels[1][y][x] = (ComposePixel){bg1 << 16, (0x8000u | 0x7c00u) << 16, 0, 31u << 24};
        }
    }
    canvas_clear(&canvas, 0);
    lift_layers(&canvas, &frame, 1, (UiRect){0, 0, 256, 192}, 10, 20, LIFT_BG1);
    CHECK(canvas.px[20][10] == UI_RGBA(251, 0, 0, 255));
    CHECK(canvas.px[20 + 191][10 + 127] == UI_RGBA(251, 0, 0, 255));
    CHECK(canvas.px[20][10 + 128] == 0);
    CHECK(canvas.px[19][10] == 0 && canvas.px[20][9] == 0);
    lift_layers(&canvas, &frame, 1, (UiRect){0, 0, 256, 192}, 300, 20, LIFT_BG3);
    CHECK(canvas.px[20][300] == UI_RGBA(0, 0, 251, 255));
    lift_layers(&canvas, &frame, 1, (UiRect){0, 0, 256, 192}, 300, 100, LIFT_BG1 | LIFT_BG3);
    CHECK(canvas.px[100][300] == UI_RGBA(251, 0, 0, 255));
    CHECK(canvas.px[100][300 + 200] == UI_RGBA(0, 0, 251, 255));
    /* a window that hides BG1 hides it from the lift too */
    frame.pixels[1][0][0].object = 29u << 24;
    canvas_clear(&canvas, 0);
    lift_layers(&canvas, &frame, 1, (UiRect){0, 0, 1, 1}, 0, 0, LIFT_BG1);
    CHECK(canvas.px[0][0] == 0);
    /* clipping at the canvas edge */
    lift_layers(&canvas, &frame, 1, (UiRect){0, 0, 256, 192}, UI_W - 2, UI_H - 2, LIFT_BG3);
    CHECK(canvas.px[UI_H - 1][UI_W - 1] == UI_RGBA(0, 0, 251, 255));
    printf("lift_test: %s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
