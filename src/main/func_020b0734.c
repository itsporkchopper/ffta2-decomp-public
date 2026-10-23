#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 pad7[9];
    u8 b10;
    u8 b11;
} A;

typedef struct {
    u8 pad0[0x13];
    u8 b13;
} D;

typedef struct {
    u16 h0, h2, h4, h6;
} X;

typedef struct {
    D *d;
    u8 pad4[4];
    u32 lo : 28;
    u32 f28 : 1;
    u32 f29 : 1;
    u32 hi : 2;
    u16 h0c;
    u16 h0e;
    u16 h10;
    u16 h12;
    A *a;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 pad1c[2];
    u16 h1e;
} O;

typedef struct {
    u8 pad0[0x32];
    s16 s32;
    s32 f34;
    u8 pad38[6];
    u8 b3e;
    u8 b3f;
} B;

typedef struct {
    s32 f0;
    s32 f4;
    u16 h8;
    u16 ha;
    s32 fc;
    s32 f10;
    u16 h14;
    u16 h16;
    s32 f18;
    s32 f1c;
    u16 h20;
    u16 h22;
    s32 f24;
    s32 f28;
    u16 h2c;
    u16 h2e;
} W;

extern X *func_020a38e8(A *a, u32 b);
extern u32 func_020b060c(O *o);
extern u32 func_020b05dc(O *o);
extern u32 func_020a4e88(u32 a);
extern u16 func_020b0654(u32 a, u32 b, u32 c);

void func_020b0734(O *o, B *b, W *w)
{
    A *a = o->a;
    u32 b3f = b->b3f;
    D *d = o->d;
    u32 c1, c2, c3, c4;
    u32 col;
    u32 h9;

    w->h16 = o->h12;
    w->h20 = o->h10;
    w->h22 = o->h12;
    w->h2c = o->h10;
    if (a != 0) {
        X *x = func_020a38e8(a, o->b1a);
        u32 hh = x != 0 ? x->h0 : 0;
        u32 yy = x != 0 ? x->h2 : 0;
        u32 ww = x != 0 ? x->h4 : 0;
        u32 ll;
        if (o->f29) {
            ww = o->h10;
        }
        ll = x != 0 ? x->h6 : 0;
        w->f0 = hh << 12;
        w->f4 = yy << 12;
        w->fc = w->f0;
        w->f10 = (yy + ll) << 12;
        w->f18 = (hh + ww) << 12;
        w->f1c = w->f10;
        w->f24 = w->f18;
        w->f28 = w->f4;
        if (d->b13 & 1) {
            s32 t0 = w->f24;
            s32 t1 = w->f0;
            w->f0 = t0 - 0x800;
            w->f24 = t1 - 0x800;
            t0 = w->f18;
            t1 = w->fc;
            w->fc = t0 - 0x800;
            w->f18 = t1 - 0x800;
        }
        if (d->b13 & 2) {
            s32 t0 = w->f10;
            s32 t1 = w->f4;
            w->f4 = t0 - 0x800;
            w->f10 = t1 - 0x800;
            t0 = w->f28;
            t1 = w->f1c;
            w->f1c = t0 - 0x800;
            w->f28 = t1 - 0x800;
        }
        *(vu32 *)0x040004a8 = (a->b6 << 26) | (func_020b060c(o) >> 3) | (a->b10 << 20) | (a->b11 << 23) | ((o->f28 ? 0 : 1) << 29);
        {
            u32 t = a->b6;
            *(vu32 *)0x040004ac = func_020b05dc(o) >> (4 - (t == 2));
        }
    } else {
        w->f0 = 0;
        w->f4 = 0;
        w->fc = 0;
        w->f10 = 0;
        w->f18 = 0;
        w->f1c = 0;
        w->f24 = 0;
        w->f28 = 0;
        *(vu32 *)0x040004a8 = 0x20000000;
    }
    *(vu32 *)0x040004a4 = (o->b1b << 24) | 0xc0 | (b->b3e << 16);
    *(vu32 *)0x04000440 = 1;
    *(vu32 *)0x04000444 = 0;
    {
        s32 t = b->f34;
        s32 u = b->s32;
        *(vu32 *)0x04000470 = (s16)o->h0c;
        *(vu32 *)0x04000470 = u + (s16)o->h0e;
        *(vu32 *)0x04000470 = -t;
    }
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    h9 = o->h1e;
    c1 = func_020b0654(func_020a4e88(((u8 *)o)[0x18]), b3f, h9);
    switch (((u8 *)o)[0x20]) {
    case 1:
        c2 = func_020b0654(func_020a4e88(((u8 *)o)[0x19]), b3f, h9);
        c3 = c1;
        c4 = c2;
        col = c2;
        break;
    case 2:
        col = func_020b0654(func_020a4e88(((u8 *)o)[0x19]), b3f, h9);
        c2 = c1;
        c3 = c1;
        c1 = col;
        c4 = col;
        break;
    default:
        c2 = c1;
        c3 = c1;
        c4 = c1;
        break;
    }
    *(vu32 *)0x04000500 = 1;
    *(vu32 *)0x04000480 = c3;
    *(vu32 *)0x04000488 = (u16)(s16)(w->f0 >> 8) | ((u16)(s16)(w->f4 >> 8) << 16);
    *(vu32 *)0x0400048c = w->h8 | (w->ha << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = c2;
    *(vu32 *)0x04000488 = (u16)(s16)(w->fc >> 8) | ((u16)(s16)(w->f10 >> 8) << 16);
    *(vu32 *)0x0400048c = w->h14 | (w->h16 << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = c4;
    *(vu32 *)0x04000488 = (u16)(s16)(w->f18 >> 8) | ((u16)(s16)(w->f1c >> 8) << 16);
    *(vu32 *)0x0400048c = w->h20 | (w->h22 << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = c1;
    *(vu32 *)0x04000488 = (u16)(s16)(w->f24 >> 8) | ((u16)(s16)(w->f28 >> 8) << 16);
    *(vu32 *)0x0400048c = w->h2c | (w->h2e << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000504 = 0;
    *(vu32 *)0x04000448 = 1;
}
