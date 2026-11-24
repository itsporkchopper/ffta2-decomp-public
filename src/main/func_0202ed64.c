#include "types.h"

typedef struct V4 { u32 a, b, c, d; } V4;
typedef struct R6 {
    u8 pad0[0x30]; u8 p30[0x10]; u8 p40[0x10]; u8 p50[0x10];
    u8 pad1[0xd8 - 0x60]; u8 pd8[0x34]; u8 p10c[0x34]; u8 p140[0x34]; u8 p174[0x34]; u8 p1a8[0x34]; u8 p1dc[0x88];
    u8 f264 : 2;
    u8 h264 : 2;
    u8 x264 : 2;
    u8 g264 : 2;
    u8 pad2[0x276 - 0x265]; u8 f276 : 1;
} R6;
typedef struct Nd { u8 pad[0x14]; struct Nd *n14; struct Nd *n18; } Nd;
typedef struct O {
    u8 pad0[0x18]; s32 cnt; u8 pad1[0x24 - 0x1c]; s32 f24; u8 pad2[0x8c - 0x28];
    V4 v8c, v9c, vac, vbc, vcc; s32 fdc, fe0, fe4, fe8; R6 *fec; u8 pad3[0xf8 - 0xf0];
    Nd *nf8; Nd *nfc; Nd *n100; u8 pad4[0x11c - 0x104]; V4 v11c;
} O;
typedef struct S { u8 pad0[0x24]; s32 f24; u8 pad1[0x50 - 0x28]; V4 v50; u8 p60[0x10]; } S;

extern void func_ov000_01ffe980(V4 *a, u8 *b);
extern s32 func_ov000_01ffe35c(s32 a);
extern s32 Curve_EvaluateChannel(u8 *a, s32 b);
extern void Curve_EvaluateVector(V4 *o, u8 *a, s32 b);
extern void func_ov000_01ffe41c(V4 *a, s32 b);
extern void Vec3_AddTo(V4 *a, V4 *b);
extern s32 func_ov000_01fff668(u8 *a, s32 b);
extern void func_0202f014(O *o, s32 a, S *s);
extern void func_0202f1a0(O *o, S *s);
extern void EfxElement_InitializeByKind(Nd *n, O *o, s32 t);

void func_0202ed64(O *o, s32 t, S *s)
{
    Nd *n;
    s32 q;
    R6 *r6 = o->fec;
    s32 rr;
    V4 a54, a44, a34, a24, a14, a04;
    volatile s32 a0;

    if (r6 == 0 || o->nfc == 0) return;
    if (r6->g264 == 3 || r6->h264 == 2) {
        if (s != 0) {
            if (s->f24 == 0) return;
            o->v11c = s->v50;
            func_ov000_01ffe980(&o->v11c, s->p60);
        } else {
            if (o->f24 == 0) return;
        }
    }
    func_0202f014(o, t, s);
    o->cnt++;
    n = o->nfc;
    {
        Nd *nx = n->n18;
        if (nx != 0) nx->n14 = 0;
        o->nfc = nx;
    }
    if (o->fec->f264 == 2 && func_ov000_01ffe35c(2) == 0) {
        if (o->n100 != 0) o->n100->n18 = n;
        n->n14 = o->n100;
        n->n18 = 0;
        o->n100 = n;
        if (o->nf8 == 0) o->nf8 = n;
    } else {
        if (o->nf8 != 0) o->nf8->n14 = n;
        n->n14 = 0;
        n->n18 = o->nf8;
        o->nf8 = n;
        if (o->n100 == 0) o->n100 = n;
    }
    q = t >> 12;
    o->fe0 = Curve_EvaluateChannel(r6->p30, q);
    o->fe4 = Curve_EvaluateChannel(r6->p40, q);
    o->fe8 = Curve_EvaluateChannel(r6->p50, q);
    Curve_EvaluateVector(&a44, r6->pd8, q);
    o->v8c = a44;
    Curve_EvaluateVector(&a34, r6->p10c, q);
    o->v9c = a34;
    Curve_EvaluateVector(&a24, r6->p140, q);
    o->vac = a24;
    if (r6->f276) {
        Curve_EvaluateVector(&a54, r6->p174, q);
        func_ov000_01ffe41c(&a54, o->cnt - 1);
        Vec3_AddTo(&o->vac, &a54);
        o->vbc.a = 0;
        o->vbc.b = 0;
        o->vbc.c = 0;
    } else {
        Curve_EvaluateVector(&a14, r6->p174, q);
        o->vbc = a14;
    }
    Curve_EvaluateVector(&a04, r6->p1a8, q);
    o->vcc = a04;
    rr = func_ov000_01fff668(r6->p1dc, q);
    a0 = rr;
    o->fdc = rr;
    if (s != 0) func_0202f1a0(o, s);
    EfxElement_InitializeByKind(n, o, t);
}
