#include "types.h"

typedef struct { u8 b[4]; } Col;
typedef struct { u32 a, b, c, d; } V16;

typedef struct {
    u8 *f0;
    s8 *f4;
    u8 *f8;
    u8 *fc;
    u8 *f10;
    u8 *f14;
    u8 pad18[0x24 - 0x18];
    u8 f24;
    u8 f25;
    u8 pad26[2];
    u32 f28;
    Col *f2c;
    V16 *f30;
    V16 *f34;
    u32 *f38;
    u8 *f3c;
    u8 pad40a[0x40 - 0x40];
    u8 f40_0 : 1;
} Obj;

extern u32 Curve_EvaluateColorChannels(void *, u32);
extern V16 Curve_EvaluateVector(void *, u32);
extern u32 Curve_EvaluateLinearIntegerChannel(void *, u32);
extern void Mtx_BuildFromRotation(void *, void *, u32);
extern void MTX_ScaleApply44(void *, void *, u32, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void EfxAux_UpdatePlaybackCurves(void *a, Obj *o)
{
    s32 i;
    s32 idx;
    Col c;
    Col d;
    Col w;
    V16 t;
    V16 t2;

    if (a == 0 || o == 0) return;
    if (o->f40_0 == 1) return;
    i = 0;
    goto c1;
b1:
    idx = o->f4[i];
    if (idx != -1) {
        u32 v, x;
        v = Curve_EvaluateColorChannels(o->f0 + i * 0x44, o->f28);
        *(u32 *)&d = v;
        *(u32 *)&c = v;
        v = Curve_EvaluateColorChannels(o->f14 + idx * 0x44, o->f28);
        *(u32 *)&o->f2c[i] = v;
        *(u32 *)&w = v;
        x = (u8)((c.b[0] * o->f2c[i].b[0]) >> 4);
        if (x > 0x1f) o->f2c[i].b[0] = 0x1f; else o->f2c[i].b[0] = x;
        x = (u8)((c.b[1] * o->f2c[i].b[1]) >> 4);
        if (x > 0x1f) o->f2c[i].b[1] = 0x1f; else o->f2c[i].b[1] = x;
        x = (u8)((c.b[2] * o->f2c[i].b[2]) >> 4);
        if (x > 0x1f) o->f2c[i].b[2] = 0x1f; else o->f2c[i].b[2] = x;
        x = (u8)((c.b[3] * o->f2c[i].b[3]) >> 4);
        if (x > 0x1f) o->f2c[i].b[3] = 0x1f; else o->f2c[i].b[3] = x;
    }
    i++;
c1:
    if (i < o->f24) goto b1;
    i = 0;
    goto c2;
b2:
    t = Curve_EvaluateVector(o->f8 + i * 0x34, o->f28);
    o->f30[i] = t;
    t2 = Curve_EvaluateVector(o->fc + i * 0x34, o->f28);
    o->f34[i] = t2;
    o->f38[i] = Curve_EvaluateLinearIntegerChannel(o->f10 + i * 16, o->f28);
    Mtx_BuildFromRotation(o->f30 + i, o->f3c + i * 64, 4);
    {
        V16 *p = o->f34 + i;
        MTX_ScaleApply44(o->f3c + i * 64, o->f3c + i * 64, p->a, p->b, p->c);
    }
    i++;
c2:
    if (i < o->f25) goto b2;
    o->f28 += 2;
}
