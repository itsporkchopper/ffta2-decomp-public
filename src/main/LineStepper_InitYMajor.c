#include "types.h"
typedef struct {
    s32 x0, y0, x1, y1;
    s32 sx, sy;
    s32 dx, dy;
    s32 err, half, cnt;
} L;
void LineStepper_InitYMajor(L *l, s32 x0, s32 y0, s32 x1, s32 y1)
{
    l->x0 = x0;
    l->y0 = y0;
    l->x1 = x1;
    l->y1 = y1;
    l->dx = x1 - x0;
    if (l->dx < 0) {
        l->dx = -l->dx;
        x0 = -1;
    } else {
        x0 = 1;
    }
    ((volatile L *)l)->sx = x0;
    x0 = *(volatile s32 *)&y1 - y0;
    l->dy = x0;
    if (l->dy < 0) {
        l->dy = -l->dy;
        x0 = -1;
    } else {
        x0 = 1;
    }
    l->sy = x0;
    l->half = l->dy >> 1;
    l->err = 0;
    l->cnt = l->dy;
    if (l->cnt == 0) {
        l->x0 = x1;
    }
}
