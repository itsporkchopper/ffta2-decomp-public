#include "types.h"
extern void *gHitRectRegistry[8];
BOOL HitRects_IsRegistered(void *hitRects)
{
    s32 i;
    if (hitRects == 0) return 0;
    i = 0;
    goto cond;
body:
    if (hitRects == gHitRectRegistry[i]) return 1;
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}
