#include "types.h"
#pragma opt_strength_reduction off
typedef struct { s32 x0, y0, x1, y1, fl; } HitRectAccess;
typedef struct { HitRectAccess r[16]; s16 n; u8 on; } HitRectSetAccess;
s32 HitRects_FindFilteredIndexAt(HitRectSetAccess *hitRects, s32 x, s32 y, u32 filterMask)
{
    s32 i;
    s32 filteredIndex;
    s32 ok;
    if (hitRects->on == 0) return -1;
    filteredIndex = 0;
    i = 0;
    goto cond;
body:
    {
        HitRectAccess *rect = &hitRects->r[i];
        if ((rect->fl & filterMask) == 0) goto next;
        if (x < rect->x0 || x > rect->x1) ok = 0;
        else if (y < rect->y0 || y > rect->y1) ok = 0;
        else ok = 1;
        if (ok != 0) return filteredIndex;
        filteredIndex++;
    }
next:
    i++;
cond:
    if (i < ((volatile HitRectSetAccess *)hitRects)->n) goto body;
    return -1;
}
