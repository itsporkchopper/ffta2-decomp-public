#include "types.h"
typedef struct { s16 x, y; u16 w, h; } UiSignedStartRect;
#pragma opt_lifetimes off
s32 UiRect_TestOverlap(UiSignedStartRect *firstRect, UiSignedStartRect *secondRect)
{
    UiSignedStartRect *lo, *hi;
    if (firstRect->x < secondRect->x) { lo = firstRect; hi = secondRect; } else { lo = secondRect; hi = firstRect; }
    if (lo->x + lo->w <= hi->x) return 0;
    if (firstRect->y < secondRect->y) { hi = secondRect; lo = firstRect; } else { hi = firstRect; lo = secondRect; }
    if (lo->y + lo->h <= hi->y) return 0;
    return 1;
}
