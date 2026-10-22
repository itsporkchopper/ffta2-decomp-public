#include "types.h"

typedef struct {
    s16 x0, y0, x1, y1;
    s16 sx, sy;
    s16 dx, dy;
    s16 err, half, cnt;
} L;

u32 func_0201ecf0(L *l)
{
    return l->cnt <= 0;
}
