#include "types.h"
extern void *gHitRectRegistry[8];
void HitRects_Register(void *p)
{
    s32 i;
    if (p == 0) return;
    i = 0;
    goto c1;
b1:
    if (p == gHitRectRegistry[i]) return;
    i++;
c1:
    if (i < 8) goto b1;
    i = 0;
    goto c2;
b2:
    if (gHitRectRegistry[i] == 0) {
        gHitRectRegistry[i] = p;
        return;
    }
    i++;
c2:
    if (i < 8) goto b2;
}
