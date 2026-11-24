#include "types.h"

typedef struct {
    s16 x0, y0, x1, y1;
    s16 sx, sy;
    s16 dx, dy;
    s16 err, half, cnt;
} L;

void LineStepper_Init(L *l, s16 x0, s16 y0, s16 x1, s16 y1)
{
    s32 d;
    l->x0 = x0;
    l->y0 = y0;
    l->x1 = x1;
    l->y1 = y1;
    l->dx = x1 - x0;
    d = l->dx;
    if (d < 0) { l->dx = -d; l->sx = -1; } else { l->sx = 1; }
    l->dy = y1 - y0;
    d = l->dy;
    if (d < 0) { l->dy = -d; l->sy = -1; } else { l->sy = 1; }
    l->half = l->dy >> 1;
    l->err = 0;
    l->cnt = l->dy;
    if (l->cnt == 0) {
        l->x0 = x1;
    }
}
