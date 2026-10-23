#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"
typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 pad7[0x10 - 7];
    u8 b10;
    u8 b11;
    u16 h12;
    u8 pad14[0x38 - 0x14];
    u32 w38;
} T;
typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
} Q;
typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1c;
    u8 b1d;
    s8 b1e;
    u8 pad1f;
    u8 pad20[4];
} E;
typedef struct {
    E e[12];
    u8 b1b0;
    s8 b1b1;
} G;
extern G data_021316ec;
extern char data_0211e260[];
extern T *func_020a370c(char *k);
extern s32 func_020a37dc(T *t, s32 i);
extern Q *func_020a38e8(T *t, s32 i);
extern s32 func_020f97d8(void);
extern s32 func_0208f048(void);
extern s32 func_0208fac0(s16 *a, s16 *b);
extern s32 func_020e6e58(u32 id, u32 f4);
extern u8 func_020e65ec(u32 id);
extern u32 func_0206dfac(u32 a, s16 *o);

void func_020e67f8(void)
{
    s16 sy = 0;
    s16 sx = 0;
    T *t;
    u32 p6;
    u32 a;
    u32 b;
    u32 c;
    u32 x0;
    u32 h;
    u32 x1;
    u8 i;
    t = func_020a370c(data_0211e260);
    p6 = t->b6;
    a = t->b10;
    b = t->b11;
    c = t->w38;
    x0 = func_020a37dc(t, 0);
    h = t->h12;
    x1 = func_020a37dc(t, 0) + h;
    if (func_020f97d8() != 0) {
        return;
    }
    if (data_021316ec.b1b1 <= 1) {
        return;
    }
    if (func_0208f048() != 0) {
        func_0208fac0(&sx, &sy);
    }
    *(vu32 *)0x40004a8 = (p6 << 26) | (c >> 3) | 0x40000000 | (a << 20) | (b << 23) | 0x20000000;
    *(vu32 *)0x40004a4 = 0x1f0000c0 | (data_021316ec.b1b1 << 16);
    *(vu32 *)0x4000500 = 1;
    *(vu32 *)0x4000480 = 0x7fff;
    i = 0;
    goto cond;
body:
    {
        E *e = &data_021316ec.e[i];
        s32 r9;
        Q *q;
        u32 hq4;
        u32 hq6;
        volatile u32 hq0;
        volatile u32 hq2;
        u32 X;
        u32 Y;
        u32 A;
        volatile u32 B;
        s16 buf[3];
        u16 xa;
        u16 xb;
        u16 ya;
        u16 yb;
        u16 nx;
        u16 ny;
        u16 pa;
        u16 pb;
        s32 tx;
        s32 ty;
        s32 tz;
        if (e->b0 == 0) {
            goto next;
        }
        if (e->f8 == 0 && e->fc == 0 && e->f10 == 0) {
            goto next;
        }
        r9 = func_020e6e58(e->b1d, e->f4);
        if (r9 == -1) {
            goto next;
        }
        if (func_020e65ec(e->b1d) == 0) {
            *(vu32 *)0x40004ac = x0 >> (4 - (p6 == 2));
        } else {
            *(vu32 *)0x40004ac = x1 >> (4 - (p6 == 2));
        }
        q = func_020a38e8(t, r9);
        hq4 = q ? q->h4 : 0;
        hq6 = q ? q->h6 : 0;
        hq0 = q ? q->h0 : 0;
        hq2 = q ? q->h2 : 0;
        X = hq0 << 12;
        Y = hq2 << 12;
        A = (hq4 << 15) >> 16;
        B = (hq6 << 15) >> 16;
        func_0206dfac(e->f4, buf);
        ya = (u16)(s16)(Y >> 8);
        yb = (u16)(s16)((Y + (hq6 << 12)) >> 8);
        *(vu32 *)0x4000444 = 0;
        tz = 0xa000 - buf[2] * 10;
        ty = buf[1] + e->b1e;
        tz = -tz;
        tx = buf[0] - sx;
        ty = ty - sy;
        ty = ty - 0x20;
        *(vu32 *)0x4000470 = tx;
        *(vu32 *)0x4000470 = ty;
        *(vu32 *)0x4000470 = tz;
        xa = (u16)(s16)(X >> 8);
        *(vu32 *)0x400046c = e->f18;
        *(vu32 *)0x400046c = e->f18;
        *(vu32 *)0x400046c = 0x1000;
        *(vu32 *)0x4000488 = xa | (ya << 16);
        nx = (u16)(s16)(-A);
        ny = (u16)(s16)(-B);
        *(vu32 *)0x400048c = nx | (ny << 16);
        *(vu32 *)0x400048c = 0;
        *(vu32 *)0x4000488 = xa | (yb << 16);
        pb = (u16)(s16)B;
        *(vu32 *)0x400048c = nx | (pb << 16);
        *(vu32 *)0x400048c = 0;
        xb = (u16)(s16)((X + (hq4 << 12)) >> 8);
        pa = (u16)(s16)A;
        *(vu32 *)0x4000488 = xb | (yb << 16);
        *(vu32 *)0x400048c = pa | (pb << 16);
        *(vu32 *)0x400048c = 0;
        *(vu32 *)0x4000488 = xb | (ya << 16);
        *(vu32 *)0x400048c = pa | (ny << 16);
        *(vu32 *)0x400048c = 0;
        *(vu32 *)0x4000448 = 1;
    }
next:
    i++;
cond:
    if (i < 12) {
        goto body;
    }
    *(vu32 *)0x4000504 = 0;
}
