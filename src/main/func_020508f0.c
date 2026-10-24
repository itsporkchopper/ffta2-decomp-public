#include "types.h"
#pragma opt_propagation off

typedef struct A {
    s32 w0;
    s16 h4;
    s16 h6;
    u8 b8;
    u8 b9;
    u16 ha;
    u16 hc;
    u8 be;
    u8 bf;
} A;
typedef struct T {
    u8 pad0[6];
    u8 b6;
    u8 pad7[9];
    u8 b10;
    u8 b11;
    u8 pad12[0x38 - 0x12];
    u32 w38;
} T;
typedef struct R { u16 h0, h2, h4, h6; } R;

extern const u8 data_0211c39c[];
extern T *func_020a370c(const void *p);
extern R *func_020a38e8(T *t, s32 i);
extern s32 func_020a37dc(T *t, s32 z);
extern s32 func_020a4e88(s32 v);
extern s32 _s32_div_f(s32 a, s32 b);

#define W(a, v) (*(vu32 *)(a) = (v))
#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16))

void func_020508f0(A *a)
{
    u32 n = a->b8;
    s32 m;
    s32 vx, vy, vw;
    T *t;
    R *r;
    u32 x0, y0, w, h;
    u32 xe, ys, ye, xs;
    s32 t1, c, u, ya, yb;
    u32 k, ang, p9, q, d;

    if (n == 0) return;
    W(0x40004a4, 0x1f00c0);
    W(0x4000444, 0);
    vy = a->h6;
    vx = a->h4;
    vw = a->w0;
    W(0x4000470, vx);
    W(0x4000470, vy + 9);
    W(0x4000470, vw);
    W(0x4000480, 0x7fff);
    m = n - 0x12;
    t = func_020a370c(data_0211c39c);
    if (t != 0) {
        r = func_020a38e8(t, 0x26);
        x0 = r ? r->h0 : 0;
        y0 = r ? r->h2 : 0;
        w = r ? r->h4 : 0;
        h = r ? r->h6 : 0;
        W(0x40004a8, (t->w38 >> 3) | (t->b6 << 26) | (t->b10 << 20) | (t->b11 << 23) | 0x20000000);
        xs = x0 << 12;
        xe = (x0 + w) << 12;
        ys = y0 << 12;
        ye = (y0 + h) << 12;
        k = (t->b6 == 2) ? 1 : 0;
        ang = func_020a37dc(t, 0);
        W(0x40004ac, ang >> (4 - k));
        t1 = (s16)(4 - (w >> 1));
        c = (s16)(-2 - h);
        u = (s16)(w + t1);
        W(0x4000500, 1);
        W(0x4000488, PK(xs) | (PK(ys) << 16));
        W(0x400048c, (u16)t1 | ((u16)c << 16));
        W(0x400048c, 0);
        W(0x4000488, PK(xs) | (PK(ye) << 16));
        W(0x400048c, 0xfffe0000 | (u16)t1);
        W(0x400048c, 0);
        W(0x4000488, PK(xe) | (PK(ye) << 16));
        W(0x400048c, 0xfffe0000 | (u16)u);
        W(0x400048c, 0);
        W(0x4000488, PK(xe) | (PK(ys) << 16));
        W(0x400048c, (u16)u | ((u16)c << 16));
        W(0x400048c, 0);
        W(0x4000504, 0);
        W(0x4000500, 1);
        ya = (s16)(m + h + 2);
        yb = (s16)(ya - h);
        W(0x4000488, PK(xs) | (PK(ye - 0x800) << 16));
        W(0x400048c, (u32)u | ((u16)yb << 16));
        W(0x400048c, 0);
        W(0x4000488, PK(xs) | (PK(ys - 0x800) << 16));
        W(0x400048c, (u32)u | ((u16)ya << 16));
        W(0x400048c, 0);
        W(0x4000488, PK(xe) | (PK(ys - 0x800) << 16));
        W(0x400048c, (u16)u | ((u16)ya << 16));
        W(0x400048c, 0);
        W(0x4000488, PK(xe) | (PK(ye - 0x800) << 16));
        W(0x400048c, (u16)u | ((u16)yb << 16));
        W(0x400048c, 0);
        W(0x4000504, 0);
    }
    W(0x40004a8, 0x20000000);
    W(0x4000480, func_020a4e88(a->be));
    W(0x4000500, 1);
    W(0x400048c, 0);
    W(0x400048c, 0xffb0);
    W(0x400048c, (u32)(u16)m << 16);
    W(0x400048c, 0xffb0);
    W(0x400048c, ((u32)(u16)m << 16) | 8);
    W(0x400048c, 0xffb0);
    W(0x400048c, 8);
    W(0x400048c, 0xffb0);
    W(0x4000504, 0);
    p9 = a->b9;
    q = a->ha;
    d = _s32_div_f(p9 * m, q);
    if (a->hc >= (s32)(q - p9)) {
        ya = m - d;
    } else {
        ya = _s32_div_f(a->hc * m, q);
    }
    W(0x4000470, 0);
    W(0x4000470, (u16)ya);
    W(0x4000470, 0);
    W(0x40004a4, 0x1f00c0);
    W(0x4000480, func_020a4e88(a->bf));
    W(0x4000500, 1);
    W(0x400048c, 0);
    W(0x400048c, 0);
    W(0x400048c, (u32)(u16)(s16)d << 16);
    W(0x400048c, 0);
    W(0x400048c, ((u32)(u16)(s16)d << 16) | 8);
    W(0x400048c, 0);
    W(0x400048c, 8);
    W(0x400048c, 0);
    W(0x4000504, 0);
    W(0x4000444, 1);
}
