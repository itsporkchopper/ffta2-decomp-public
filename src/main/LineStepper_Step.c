#include "types.h"

typedef struct {
    s16 x0, y0, x1, y1;
    s16 sx, sy;
    s16 dx, dy;
    s16 err, half, cnt;
} L;

void LineStepper_Step(L *l)
{
    if (l->cnt <= 0) {
        return;
    }
    l->cnt--;
    l->y0 = l->y0 + l->sy;
    l->err = l->err + l->dx;
    goto cond;
body:
    l->x0 = l->x0 + l->sx;
    l->err = l->err - l->dy;
cond:
    if (l->err >= l->dy) goto body;
    if (l->half <= 0) {
        return;
    }
    if (l->err < l->half) {
        return;
    }
    l->err = l->err - l->dy;
    l->x0 = l->x0 + l->sx;
}
