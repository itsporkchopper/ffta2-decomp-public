#include "types.h"
typedef struct { s32 a, b, c, d; } V;
typedef struct { u8 pad[0x1e5]; u8 f1e5_0 : 1; u8 f1e5_1 : 1; u8 pad2[0x7f]; u8 f265_0 : 1; u8 f265_1 : 1; } D;
typedef struct { u8 pad[0xe0]; u8 *d; u8 pad2[0xc]; s32 f0f0; u8 pad3[0xa0]; s32 f194; s32 f198; } S;
extern s32 func_020286b0(S *s);
extern s32 func_02029ee4(u8 *a, S *s, u8 *c, V *out);
extern void func_020284b8(u8 *a, s32 b, V *c, V *d, V *e, s32 f);
extern void func_020283a0(u8 *a, s32 b, V *c, V *d, V *e);
extern s32 func_ov000_01ffe910(V *a, V *b);
extern s32 func_02002b60(s32 a, s32 b);
extern s32 func_ov000_01ffeff4(u8 *a, s32 b);
extern void func_ov000_01ffe980(V *a, V *b);
extern void func_ov000_01ffe444(V *a, s32 b);
extern void func_ov000_01ffe94c(V *a, V *b);
extern void func_ov000_01ffe198(s32 t, V *a, V *out);
extern void func_02028874(S *s, V *v);

#pragma opt_lifetimes off
s32 func_02029990(S *self, u32 unused)
{
    V Dv, C, B, A, out;
    s32 l2;
    s32 a;
    s32 t;
    u8 *d;
    s32 e;
    s32 l3;
    s32 r;
    d = self->d;

    if (func_020286b0(self) == 0) return 1;
    if (func_02029ee4(d + 0xac, self, (u8 *)self + 0xfc, &A) == 0) return 0;
    if (func_02029ee4(d + 0x130, self, (u8 *)self + 0x148, &Dv) == 0) return 0;
    if (((D *)d)->f1e5_1) {
        func_020284b8(d + 0x1b4, self->f0f0, &A, &Dv, &B, self->f194);
    } else {
        func_020283a0(d + 0x1b4, self->f0f0, &A, &Dv, &B);
    }
    if (((D *)d)->f265_1) {
        func_020284b8(d + 0x234, self->f0f0, &A, &Dv, &C, self->f198);
    } else {
        func_020283a0(d + 0x234, self->f0f0, &A, &Dv, &C);
    }
    a = func_ov000_01ffe910(&B, &A);
    l2 = func_ov000_01ffe910(&C, &B);
    l3 = func_ov000_01ffe910(&Dv, &C);
    t = (a + l2 + l3) << 1;
    if (t == 0) return 1;
    a = func_02002b60(a, t);
    e = func_02002b60(l2, t) + (a << 1);
    l2 = a << 1;
    l3 = 0x1000 - func_02002b60(l3, t);
    r = func_ov000_01ffeff4(d + 0x2b4, self->f0f0);
    if (r < a) {
        if (l2 == 0) {
            out = A;
        } else {
            l3 = func_02002b60(r, l2);
            func_ov000_01ffe980(&B, &A);
            func_ov000_01ffe444(&B, l3);
            func_ov000_01ffe94c(&B, &A);
            out = B;
        }
    } else if (r >= l3) {
        s32 k = (0x1000 - l3) << 1;
        if (k == 0) {
            out = Dv;
        } else {
            l3 = func_02002b60(r - (0x1000 - k), k);
            func_ov000_01ffe980(&Dv, &C);
            func_ov000_01ffe444(&Dv, l3);
            func_ov000_01ffe94c(&Dv, &C);
            out = Dv;
        }
    } else if (r < e) {
        s32 k = e - a;
        if (k == 0) {
            out = B;
        } else {
            func_ov000_01ffe198(func_02002b60(r - a, k), &A, &out);
        }
    } else {
        s32 k = l3 - e;
        if (k == 0) {
            out = C;
        } else {
            func_ov000_01ffe198(func_02002b60(r - e, k), &B, &out);
        }
    }
    func_02028874(self, &out);
    return 1;
}
