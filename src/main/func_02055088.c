#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct {
    u8 n;
    u8 pad1[3];
    u8 *s[0x80];
    u8 *t[0x80];
    u8 pad2[0x50c - 0x404];
    u8 b50c0 : 1;
} Lst;
typedef struct {
    u8 pad0[0x14];
    u16 w14;
    u8 pad16[0x678 - 0x16];
    s32 f678;
    s32 f67c;
    u8 pad680[0x68d - 0x680];
    u8 b68d;
} Obj;
typedef struct {
    u8 pad0[0x18];
    u16 h18;
    u8 pad1a[0x2c - 0x1a];
    s32 f2c;
    u8 b30;
    u8 b31;
    u8 pad32[2];
    u8 *f34;
    u8 b38;
} Cfg;

extern u8 func_02085414(u8 *s, s32 z);
extern u8 func_020855cc(u8 *s);

void func_02055088(Obj *o0, Cfg *c0, Lst *l0, s32 minw0)
{
    Lst *l = l0;
    Cfg *c = c0;
    Obj *o = o0;
    s32 i;
    u8 w;
    u32 maxw;
    u32 z;
    s32 minw = minw0;
    s32 extra;
    u32 t;
    switch (o->f678) {
    case 0:
    case 2: {
        u16 h = c->h18;
        o->w14 = h;
        if (minw > h) o->w14 = minw;
        return;
    }
    case 1:
    case 3:
        maxw = c->h18;
        extra = 0;
        if (o->f67c == 2) extra = 6;
        i = 0;
        z = i;
        goto c1;
    b1:
        w = func_02085414(l->s[i], z);
        if (l->t[i] != 0 && c->f2c == 2) {
            if (l->b50c0 == 1) t = func_020855cc(l->t[i]);
            else t = func_02085414(l->t[i], 0);
            w += t;
            w &= 0xff;
            w += c->b30 + c->b31;
            w &= 0xff;
        }
        if ((s32)w > (s32)maxw) maxw = w;
        i++;
    c1:
        if (i < l->n) goto b1;
        if (c->f2c == 1) {
            z = 0;
            i = z;
            goto c2;
        b2:
            if (l->t[i] != 0) {
                if (l->b50c0 == 1) w = func_020855cc(l->t[i]);
                else w = func_02085414(l->t[i], 0);
                t = (u8)(w + (c->b30 + c->b31));
                if (z < t) z = t;
            }
            i++;
        c2:
            if (i < l->n) goto b2;
            maxw = (u16)(maxw + z);
        }
        if (o->b68d < l->n) {
            o->w14 = maxw + 0x22 + extra;
            if (o->f67c == 2) {
                t = func_02085414(c->f34, 0);
                if ((s32)(t + 0x21) > o->w14) o->w14 = t + 0x21;
            }
        } else {
            o->w14 = maxw + 0x18 + extra;
            if (o->f67c == 2) {
                t = func_02085414(c->f34, 0);
                if ((s32)(t + 0x17) > o->w14) o->w14 = t + 0x17;
            }
        }
        if (c->b38 > o->w14) o->w14 = c->b38;
        if (minw > o->w14) o->w14 = minw;
        break;
    }
}
