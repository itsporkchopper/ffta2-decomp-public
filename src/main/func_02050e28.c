#pragma opt_propagation off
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
extern s32 func_020ca6e0(s32 v);
extern void func_0204c98c(void *p, s32 a, s32 b, s32 c, s16 *out);
extern void func_020ca730(s32 h, s32 *r, s32 n);
extern void func_020ca9bc(s32 h);

#pragma opt_lifetimes off
void func_02050e28(O *o)
{
    s32 rc[4];
    s16 out[2];
    s32 x1;
    s32 z;
    s16 *po;
    s32 i;
    s32 x0;
    o->f1a0 = 4;
    o->f1a4 = 2;
    o->f19c = func_020ca6e0(0);
    if (o->f19c != 0) {
        s32 w = o->w14;
        x0 = o->x;
        i = 0;
        if (o->b698 != 0) w -= 0x12;
        x1 = x0 + w;
        po = out;
        z = 0;
        goto cond;
    body:
        func_0204c98c((u8 *)o + 0x274, o->b68c, i + (o->b68e - o->b68f), z, po);
        rc[0] = x0;
        rc[2] = x1;
        rc[1] = out[0];
        rc[3] = out[0] + 0x10;
        func_020ca730(o->f19c, rc, 1);
        i++;
    cond:
        if (i < o->b68d) goto body;
        if (o->b698 != 0) {
            rc[0] = o->x + o->w14 - 0xd;
            rc[1] = o->y + o->h904 + 9;
            rc[2] = rc[0] + 0xc;
            rc[3] = rc[1] + o->b699 - 0x12;
            func_020ca730(o->f19c, rc, 2);
            rc[1] = o->y + o->h904 - 2;
            rc[3] = rc[1] + 0xb;
            func_020ca730(o->f19c, rc, 2);
            rc[1] = o->y + o->h904 + o->b699 - 9;
            rc[3] = rc[1] + 0xb;
            func_020ca730(o->f19c, rc, 2);
        }
        func_020ca9bc(o->f19c);
    }
    o->h902 = o->b68f;
    o->h900 = o->h902;
    o->b906 = 0;
}
