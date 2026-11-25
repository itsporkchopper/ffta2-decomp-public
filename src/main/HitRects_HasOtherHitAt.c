#include "types.h"
typedef struct { u8 p[0x142]; u8 on; } W;
extern W *gHitRectRegistry[8];
extern s32 HitRects_FindAt(W *w, s32 x, s32 y, u32 m);
u32 HitRects_HasOtherHitAt(W *self, s32 x, s32 y)
{
    s32 i = 0;
    goto cond;
body:
    {
        W *w = gHitRectRegistry[i];
        if (w != 0 && self != w && w->on != 0) {
            if (HitRects_FindAt(w, x, y, 0x1f) != -1) return 1;
        }
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}
