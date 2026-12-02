/* The canvas placement (port/ui/present_fit.c). */
#include <stdio.h>

#include "present_fit.h"

static int failures;
static void expect(int w, int h, int scale, UiRect area)
{
    UiFit f = ui_fit(w, h);
    if (f.scale != scale || f.area.x != area.x || f.area.y != area.y || f.area.w != area.w || f.area.h != area.h) {
        printf("FAIL ui_fit(%d,%d) = {%d,{%d,%d,%d,%d}}\n", w, h, f.scale, f.area.x, f.area.y, f.area.w, f.area.h);
        failures++;
    }
}

int main(void)
{
    expect(1280, 720, 2, (UiRect){0, 0, 1280, 720});
    expect(1920, 1080, 3, (UiRect){0, 0, 1920, 1080});
    expect(2560, 1440, 4, (UiRect){0, 0, 2560, 1440});
    expect(3840, 2160, 6, (UiRect){0, 0, 3840, 2160});
    expect(1440, 900, 2, (UiRect){80, 90, 1280, 720});
    expect(800, 600, 1, (UiRect){80, 120, 640, 360});
    expect(600, 400, 0, (UiRect){0, 31, 600, 337});
    expect(300, 600, 0, (UiRect){0, 216, 300, 168});
    expect(1, 1, 0, (UiRect){0, 0, 1, 1});
    printf("present_fit_test: %s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
