#include "types.h"
extern void *gHitRectRegistry[8];
void HitRects_Unregister(void *p)
{
    s32 i = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    goto cond;
body:
    if (p == 0) {
        gHitRectRegistry[i] = (void *)z2;
    } else if (p == gHitRectRegistry[i]) {
        gHitRectRegistry[i] = (void *)z1;
    }
    i++;
cond:
    if (i < 8) goto body;
}
