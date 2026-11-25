#include "types.h"
#pragma opt_strength_reduction off
typedef struct { s32 x0, y0, x1, y1, fl; } R;
typedef struct { R r[16]; s16 n; u8 on; } W;
s32 HitRects_FindFilteredIndexAt(W *w, s32 x, s32 y, u32 m)
{
    s32 i;
    s32 j;
    s32 ok;
    if (w->on == 0) return -1;
    j = 0;
    i = 0;
    goto cond;
body:
    {
        R *e = &w->r[i];
        if ((e->fl & m) == 0) goto next;
        if (x < e->x0 || x > e->x1) ok = 0;
        else if (y < e->y0 || y > e->y1) ok = 0;
        else ok = 1;
        if (ok != 0) return j;
        j++;
    }
next:
    i++;
cond:
    if (i < ((volatile W *)w)->n) goto body;
    return -1;
}
