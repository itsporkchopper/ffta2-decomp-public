#include "types.h"

typedef struct Obj {
    u8 pad0[0x88];
    u32 f88_a : 8;
    u32 f88_pad : 8;
    s32 f88_16 : 1;
    s32 f88_17 : 3;
    s32 f88_20 : 1;
    u8 pad8c[4];
} Obj;

extern u32 Touch_GetFlags(Obj *o);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(void *p, s32 a, s32 b, s32 c);

s32 UiTextPanel_PollTouchState(Obj *o)
{
    u32 r5;
    s32 r;
    u8 x[2];

    r5 = Touch_GetFlags(o);
    r = Touch_GetPos(&x[1], &x[0]);
    if (o == 0) return 0;
    if (o->f88_16 == 0) return 0;
    if (r5 == 0 || r == 0) return 0;
    r = HitRects_FindAt((u8 *)o + 0x8c, x[1], x[0], 1);
    if (r >= 0) {
        if (o->f88_20 == 0 && (r5 & 2) != 0) {
            o->f88_a = 1;
            return 3;
        }
        if ((r5 & 0xc) != 0) {
            if (o->f88_20 != 0) o->f88_a = 1;
            return 4;
        }
        return 1;
    }
    return 0;
}
