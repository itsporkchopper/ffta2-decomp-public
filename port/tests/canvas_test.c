/* The one-screen canvas (port/ui/canvas.c). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas.h"

static int failures;
#define CHECK(cond) do { if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

static Canvas canvas;

int main(int argc, char **argv)
{
    /* blending */
    canvas_clear(&canvas, UI_RGBA(200, 100, 0, 255));
    canvas_fill(&canvas, (UiRect){0, 0, 1, 1}, UI_RGBA(0, 0, 128, 128));
    CHECK(canvas.px[0][0] == UI_RGBA(100, 50, 128, 255));
    canvas_fill(&canvas, (UiRect){-5, -5, 3, 3}, UI_RGBA(1, 1, 1, 255)); /* off canvas */
    CHECK(canvas.px[0][0] == UI_RGBA(100, 50, 128, 255));
    CHECK(ui_rgb555(0x7fff) == UI_RGBA(251, 251, 251, 255));
    CHECK(ui_rgb555(0x001f) == UI_RGBA(251, 0, 0, 255));
    CHECK(ui_rgb555(0x0010) == UI_RGBA(130, 0, 0, 255));

    /* blit clips to the clip rect and the canvas */
    unsigned int pixels[24 * 24];
    for (int i = 0; i < 24 * 24; i++)
        pixels[i] = UI_RGBA(i % 24, i / 24, 7, 255);
    UiImage img = {24, 24, pixels};
    canvas_clear(&canvas, 0);
    canvas_blit(&canvas, (UiRect){10, 10, 5, 5}, 8, 8, &img, (UiRect){0, 0, 24, 24});
    CHECK(canvas.px[9][9] == 0 && canvas.px[15][15] == 0);
    CHECK(canvas.px[10][10] == UI_RGBA(2, 2, 7, 255));
    CHECK(canvas.px[14][14] == UI_RGBA(6, 6, 7, 255));
    canvas_blit(&canvas, (UiRect){0, 0, UI_W, UI_H}, UI_W - 4, UI_H - 4, &img, (UiRect){0, 0, 24, 24});
    CHECK(canvas.px[UI_H - 1][UI_W - 1] == UI_RGBA(3, 3, 7, 255));
    canvas_blit(&canvas, (UiRect){0, 0, UI_W, UI_H}, -20, -20, &img, (UiRect){0, 0, 24, 24});
    CHECK(canvas.px[0][0] == UI_RGBA(20, 20, 7, 255));

    /* nine-slice: corners kept, edges tiled with the source's middle period */
    canvas_clear(&canvas, 0);
    canvas_nine(&canvas, (UiRect){100, 100, 64, 40}, &img, (UiRect){0, 0, 24, 24}, 8);
    for (int y = 0; y < 8; y++)
        for (int x = 0; x < 8; x++) {
            CHECK(canvas.px[100 + y][100 + x] == pixels[y * 24 + x]);
            CHECK(canvas.px[100 + 32 + y][100 + 56 + x] == pixels[(16 + y) * 24 + 16 + x]);
        }
    for (int x = 8; x < 56; x++)
        CHECK(canvas.px[100][100 + x] == pixels[8 + (x - 8) % 8]);
    CHECK(canvas.px[99][120] == 0 && canvas.px[140][120] == 0 && canvas.px[120][164] == 0);

    /* dim */
    canvas_clear(&canvas, UI_RGBA(100, 100, 100, 255));
    canvas_dim(&canvas, (UiRect){0, 0, 1, 1}, 255);
    CHECK(canvas.px[0][0] == UI_RGBA(0, 0, 0, 255));

    /* PNG */
    if (argc > 1) {
        CHECK(canvas_write_png(&canvas, argv[1]) == 0);
        FILE *f = fopen(argv[1], "rb");
        unsigned char sig[8] = {0};
        CHECK(f && fread(sig, 1, 8, f) == 8 && sig[1] == 'P');
        if (f) fclose(f);
    }
    printf("canvas_test: %s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
