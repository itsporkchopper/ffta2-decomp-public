#include "types.h"
typedef struct { u8 p[0x142]; u8 on; } HitRectEnableAccess;
extern HitRectEnableAccess *gHitRectRegistry[8];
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
