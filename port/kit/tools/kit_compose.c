/* kit_compose ROM SCENE.kit OUT.png [TICK [SCALE [FRAMES [STEP]]]] [NAME=VALUE ...]
 *
 * Render a kit scene file (640 x 360, 16:9). SCALE 2 gives 1280 x 720, 3
 * gives 1920 x 1080. The scene is a template (kit_template.h): each
 * NAME=VALUE argument is a variable for its $NAME places, and $(...)
 * expressions see the tick.
 *
 * With FRAMES above 1 the output is an animated PNG: FRAMES pictures
 * starting at TICK, STEP ticks apart (default 2, 30 a second). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "kit_record.h"
#include "kit_screen.h"
#include "kit_template.h"

enum { MAX_VARS = 64 };

static Canvas canvas;

int main(int argc, char **argv)
{
    static KitVar vars[MAX_VARS];
    const char *plain[8] = {0};
    int nvars = 0, nplain = 0;
    for (int i = 1; i < argc; i++) {
        char *eq = strchr(argv[i], '=');
        if (nplain >= 3 && eq && eq != argv[i] && nvars < MAX_VARS) {
            *eq = 0;
            vars[nvars].name = argv[i], vars[nvars].value = eq + 1, nvars++;
        } else if (nplain < 8)
            plain[nplain++] = argv[i];
    }
    if (nplain < 3) {
        fprintf(stderr, "usage: kit_compose ROM SCENE.kit OUT.png [TICK [SCALE [FRAMES [STEP]]]] [NAME=VALUE ...]\n");
        return 2;
    }
    if (kit_open(plain[0]) != 0) {
        fprintf(stderr, "kit_compose: cannot open %s\n", plain[0]);
        return 1;
    }
    unsigned int tick = nplain > 3 ? (unsigned int)atoi(plain[3]) : 0;
    int scale = nplain > 4 ? atoi(plain[4]) : 1, frames = nplain > 5 ? atoi(plain[5]) : 1;
    int step = nplain > 6 ? atoi(plain[6]) : 2;
    if (scale < 1 || scale > 6 || frames < 1 || frames > 3600 || step < 1 || step > 600) {
        fprintf(stderr, "kit_compose: SCALE is 1-6, FRAMES 1-3600, STEP 1-600\n");
        return 2;
    }
    KitRecorder *recorder = NULL;
    if (frames > 1 && !(recorder = kit_record_begin(plain[2], UI_W, UI_H, scale, step))) {
        fprintf(stderr, "kit_compose: cannot write %s\n", plain[2]);
        return 1;
    }
    char error[256], first[256] = "";
    int worst = 0;
    for (int f = 0; f < frames; f++) {
        canvas_clear(&canvas, 0);
        int failed = kit_template_draw_file(&canvas, KIT_ALL, plain[1], vars, nvars, tick + (unsigned int)(f * step), error,
                                            sizeof error);
        if (failed < 0) {
            fprintf(stderr, "kit_compose: cannot read %s\n", plain[1]);
            if (recorder)
                kit_record_end(recorder);
            return 1;
        }
        if (failed > worst) {
            worst = failed;
            snprintf(first, sizeof first, "%s", error);
        }
        if (recorder && kit_record_frame(recorder, &canvas, 0, 0) != 0)
            break;
    }
    if (worst)
        fprintf(stderr, "kit_compose: %d line(s) failed; first: %s\n", worst, first);
    int wrote = recorder ? kit_record_end(recorder) : kit_canvas_write_png_scaled(&canvas, KIT_ALL, scale, plain[2]);
    if (wrote != 0) {
        fprintf(stderr, "kit_compose: cannot write %s\n", plain[2]);
        return 1;
    }
    return worst ? 1 : 0;
}
