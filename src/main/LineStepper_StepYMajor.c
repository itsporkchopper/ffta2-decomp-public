#include "types.h"
typedef struct {
    s32 x0, y0, x1, y1;
    s32 sx, sy;
    s32 dx, dy;
    s32 err, half, cnt;
} L;
void LineStepper_StepYMajor(L *l)
{
    if (l->cnt <= 0) {
        return;
    }
    l->cnt--;
    l->y0 += l->sy;
    l->err += l->dx;
    goto c;
b:
    l->x0 += l->sx;
    l->err -= l->dy;
c:
    if (l->err >= l->dy) goto b;
    if (l->half <= 0) {
        return;
    }
    if (l->err < l->half) {
        return;
    }
    l->err = l->err - l->dy;
    l->x0 += l->sx;
}
