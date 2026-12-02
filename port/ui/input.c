#include "input.h"

int ui_window_to_canvas(UiFit fit, float px, float py, float *cx, float *cy)
{
    if (fit.area.w <= 0 || fit.area.h <= 0)
        return 0;
    float x = (px - fit.area.x) * UI_W / fit.area.w, y = (py - fit.area.y) * UI_H / fit.area.h;
    *cx = x;
    *cy = y;
    return x >= 0 && y >= 0 && x < UI_W && y < UI_H;
}

enum { QUEUE = 256 };
typedef struct { unsigned int keys; int touching, x, y, frames; } Step;
static Step queue[QUEUE];
static int head, count;
static unsigned int request_scene, current_scene;

static void push(Step step)
{
    if (count == QUEUE)
        return;
    if (!count)
        request_scene = current_scene;
    queue[(head + count++) % QUEUE] = step;
}

void ui_input_scene(unsigned int scene) { current_scene = scene; }
int ui_input_pending(void) { return count; }

void ui_inject_buttons(unsigned int keys, int frames)
{
    push((Step){keys, 0, 0, 0, frames < 1 ? 1 : frames});
    push((Step){0, 0, 0, 0, 1});
}

void ui_inject_touch(int x, int y, int frames)
{
    push((Step){0, 1, x, y, frames < 1 ? 1 : frames});
    push((Step){0, 0, 0, 0, 1});
}

UiInjection ui_input_take(unsigned int scene)
{
    if (count && scene != request_scene) {
        head = count = 0;
        return (UiInjection){0};
    }
    if (!count)
        return (UiInjection){0};
    Step *step = &queue[head];
    UiInjection out = {step->keys, step->touching, step->x, step->y, 1};
    if (--step->frames <= 0) {
        head = (head + 1) % QUEUE;
        if (--count)
            request_scene = scene;
    }
    return out;
}
