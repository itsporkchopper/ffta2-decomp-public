#include "types.h"

typedef struct O {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    u16 w14;
    u8 pad16[0x19c - 0x16];
    s32 f19c;
    s32 f1a0;
    s32 f1a4;
    u8 pad1a8[0x68c - 0x1a8];
    u8 b68c, b68d, b68e, b68f;
    u8 pad690[8];
    u8 b698, b699;
    u8 pad69a[0x900 - 0x69a];
    s16 h900;
    s16 h902;
    s16 h904;
    u8 b906;
} O;
extern s32 HitRects_InitIndexedStorage(s32 v);
extern void TextObject_GetArrayPosition(void *p, s32 a, s32 b, s32 c, s16 *out);
extern void HitRects_Add(s32 h, s32 *r, s32 n);
extern void HitRects_Register(s32 h);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void Obj_InitListHitRects(O *o)
{
    s32 rc[4];
    s16 out[2];
    s32 i;
    s32 x0;
    o->f1a0 = 4;
    o->f1a4 = 2;
    o->f19c = HitRects_InitIndexedStorage(0);
    if (o->f19c != 0) {
        s32 w = o->w14;
        x0 = o->x;
        if (o->b698 != 0) w -= 0x12;
        i = 0;
        goto cond;
    body:
        TextObject_GetArrayPosition((u8 *)o + 0x274, o->b68c, i + (o->b68e - o->b68f), 0, out);
        rc[0] = x0;
        rc[2] = x0 + w;
        rc[1] = out[0];
        rc[3] = out[0] + 0x10;
        HitRects_Add(o->f19c, rc, 1);
        i++;
    cond:
        if (i < o->b68d) goto body;
        if (o->b698 != 0) {
            rc[0] = o->x + o->w14 - 0xd;
            rc[1] = o->y + o->h904 + 9;
            rc[2] = rc[0] + 0xc;
            rc[3] = rc[1] + o->b699 - 0x12;
            HitRects_Add(o->f19c, rc, 2);
            rc[1] = o->y + o->h904 - 2;
            rc[3] = rc[1] + 0xb;
            HitRects_Add(o->f19c, rc, 2);
            rc[1] = o->y + o->h904 + o->b699 - 9;
            rc[3] = rc[1] + 0xb;
            HitRects_Add(o->f19c, rc, 2);
        }
        HitRects_Register(o->f19c);
    }
    o->h902 = o->b68f;
    o->h900 = o->h902;
    o->b906 = 0;
}
