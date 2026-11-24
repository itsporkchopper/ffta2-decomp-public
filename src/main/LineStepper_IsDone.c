#include "types.h"

typedef struct {
    s16 x0, y0, x1, y1;
    s16 sx, sy;
    s16 dx, dy;
    s16 err, half, cnt;
} L;

u32 LineStepper_IsDone(L *l)
{
    return l->cnt <= 0;
}
