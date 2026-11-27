#include "types.h"

extern s32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *x, u8 *y);
extern s32 HitRects_HasOtherHitAt(s32 a, s32 x, s32 y);
extern void MapCursor_GetScreenPosition(s16 *x, s16 *y);
extern s32 UiTextPanel_GetTouchStateById(s32 a);

typedef struct W { u8 y, x; s16 cy, cx; } W;

static inline s32 inb(s32 cx, s32 cy, W *p)
{
    s32 l = cx - 0x10;
    s32 t = cy - 8;
    s32 r = l + 0x20;
    s32 b = t + 0x10;
    s32 yy = p->y;
    s32 xx = p->x;
    if (xx < l || xx > r) return 0;
    if (yy < t || yy > b) return 0;
    return 1;
}

s32 Battle_ApplyTouchConfirmCancel(s32 r)
{
    W w;

    if (Touch_GetFlags() & 2) {
        if (Touch_GetPos(&w.x, &w.y) != 0) {
            if (HitRects_HasOtherHitAt(0, w.x, w.y) == 0) {
                MapCursor_GetScreenPosition(&w.cx, &w.cy);
                if (inb(w.cx, w.cy, &w) != 0) r = 1;
            } else {
                if (UiTextPanel_GetTouchStateById(3) == 3) r = 2;
            }
        }
    }
    return r;
}
