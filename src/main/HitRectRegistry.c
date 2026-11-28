#include "types.h"

void *gHitRectRegistry[8];

typedef struct { u8 p[0x142]; u8 on; } HitRectEnableAccess;
extern s32 HitRects_FindAt(HitRectEnableAccess *w, s32 x, s32 y, u32 m);
u32 HitRects_HasOtherHitAt(HitRectEnableAccess *self, s32 x, s32 y)
{
    s32 i = 0;
    goto cond;
body:
    {
        HitRectEnableAccess *otherSet = gHitRectRegistry[i];
        if (otherSet != 0 && self != otherSet && otherSet->on != 0) {
            if (HitRects_FindAt(otherSet, x, y, 0x1f) != -1) return 1;
        }
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}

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
