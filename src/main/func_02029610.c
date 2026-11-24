#include "types.h"

typedef struct { s32 v[4]; } V;
typedef struct { u8 pad0[0xe0]; u8 *p; u8 pad1[0xc]; s32 f0; u8 pad2[0xa0]; s32 r194; } S;
typedef struct { u8 pad[0x1e5]; u8 b0 : 1; u8 b1 : 1; } M;

extern s32 func_020286b0(void *self);
extern s32 Curve_EvaluateAttachedPosition(void *a, void *b, void *c, void *d);
extern s32 Curve_EvaluateChannel(void *p, s32 a);
extern void func_ov000_01ffe980(void *a, void *b);
extern void func_ov000_01ffe444(void *a, s32 b);
extern void Vec3_AddTo(void *a, void *b);
extern void func_ov000_01ffe198(s32 k, void *a, void *d);
extern s32 func_ov000_01ffe910(void *a, void *b);
extern void func_020284b8(void *p, s32 f, void *a, void *b, void *c, s32 x);
extern void func_020283a0(void *p, s32 f, void *a, void *b, void *c);
extern s32 FX_Div(s32 a, s32 b);
extern void func_02028874(void *self, void *v);

s32 func_02029610(S *self, s32 msg)
{
    u8 *p = self->p;
    s32 n6, n7, tot, x6, x7, t, k;
    V b;
    V c;
    V a;
    V d;
    if (func_020286b0(self) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(p + 0xac, self, (u8 *)self + 0xfc, &a) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(p + 0x130, self, (u8 *)self + 0x148, &b) == 0) return 0;
    if (((M *)p)->b1) {
        func_020284b8(p + 0x1b4, self->f0, &a, &b, &c, self->r194);
    } else {
        func_020283a0(p + 0x1b4, self->f0, &a, &b, &c);
    }
    n6 = func_ov000_01ffe910(&c, &a);
    n7 = func_ov000_01ffe910(&b, &c);
    tot = (n6 + n7) * 2;
    if (tot == 0) return 1;
    x6 = FX_Div(n6, tot);
    x7 = 0x1000 - FX_Div(n7, tot);
    t = Curve_EvaluateChannel(p + 0x234, self->f0);
    if (t <= x6) {
        if (x6 * 2 == 0) {
            d = a;
        } else {
            k = FX_Div(t, x6 * 2);
            func_ov000_01ffe980(&c, &a);
            func_ov000_01ffe444(&c, k);
            Vec3_AddTo(&c, &a);
            d = c;
        }
    } else if (t >= x7) {
        if (0x1000 - x6 * 2 == 0) {
            d = b;
        } else {
            k = FX_Div(t - x6 * 2, 0x1000 - x6 * 2);
            func_ov000_01ffe980(&b, &c);
            func_ov000_01ffe444(&b, k);
            Vec3_AddTo(&b, &c);
            d = b;
        }
    } else {
        if (x7 - x6 == 0) {
            d = c;
        } else {
            k = FX_Div(t - x6, x7 - x6);
            func_ov000_01ffe198(k, &a, &d);
        }
    }
    func_02028874(self, &d);
    return 1;
}
