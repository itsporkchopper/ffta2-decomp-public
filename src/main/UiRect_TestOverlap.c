#include "types.h"
typedef struct { s16 x, y; u16 w, h; } R;
#pragma opt_lifetimes off
s32 UiRect_TestOverlap(R *a, R *b)
{
    R *lo, *hi;
    if (a->x < b->x) { lo = a; hi = b; } else { lo = b; hi = a; }
    if (lo->x + lo->w <= hi->x) return 0;
    if (a->y < b->y) { hi = b; lo = a; } else { hi = a; lo = b; }
    if (lo->y + lo->h <= hi->y) return 0;
    return 1;
}
