#include "types.h"

typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;
typedef struct { u32 m[16]; } M4;

typedef struct {
    u8 pad0[0x251];
    u8 f251;
    u8 pad252[0x264 - 0x252];
    u8 a0 : 2;
    u8 a2 : 2;
    u8 a4 : 2;
    u8 a6 : 2;
    u8 b0 : 5;
    u8 b5 : 1;
} R;

typedef struct {
    u8 pad[0x1f2];
    u16 p : 11;
    u16 f : 1;
} G;

extern G *gEfxCurrentInstance;

extern V16 Curve_EvaluateVector(void *, u32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, s32);
extern s32 Rand_NextBelowForEffects(s32);
extern void Mtx_BuildBasisFromYDirection(void *, void *, void *);
extern void Vec3_AddTo(void *, void *);
extern void Mtx_BuildFromRotation(void *, void *, u32);
extern void MTX_ScaleApply44(void *, void *, u32, u32, u32);
extern void Mtx_BuildBasisFromXDirection(void *, void *, void *);
extern void MTX_Concat44(void *, void *, void *);
extern s32 Rand_NextBelow(s32);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern void Vec3_NormalizeWithZeroW(void *);
extern void Vec3_MultiplyFx32InPlace(void *, s32);
extern void EfxNodeResource_ApplyAttachmentTransform(void *);

void EfxNode_EvaluateDiscreteRadialEmission(u8 *o, s32 t)
{
    R *r = *(R **)(o + 0xec);
    s32 q = t >> 12;
    V16 vb;
    V16 va;
    V16 s;
    V16 vc;
    V16 vd;
    M4 m2;
    M4 m1;
    /*S*/
    s32 w1;
    s32 w4;
    s32 w0;
    s32 v;
    /*E*/

    va = Curve_EvaluateVector((u8 *)r + 0xa4, q);
    w0 = Curve_EvaluateChannel((u8 *)r + 0x27c, q);
    w1 = Curve_EvaluateLinearIntegerChannel((u8 *)r + 0x28c, q);
    vb = Curve_EvaluateVector((u8 *)r + 0x29c, q);
    if (gEfxCurrentInstance->f) {
        Vec3_AddTo(&va, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    vc = Curve_EvaluateVector((u8 *)r + 0x2d0, q);
    w4 = Curve_EvaluateChannel((u8 *)r + 0x60, q);
    if (w1 == 0) return;
    Mtx_BuildFromRotation(&vb, &m2, r->f251);
    MTX_ScaleApply44(&m2, &m2, vc.x, vc.y, vc.z);
    switch (r->a6) {
    case 1:
    case 2:
        break;
    case 3:
        Mtx_BuildBasisFromYDirection(&m1, o + 0x11c, o + 0x12c);
        MTX_Concat44(&m2, &m1, &m2);
    }
    switch (r->a4) {
    case 0:
    case 1:
    case 2:
    default:
        v = Rand_NextBelowForEffects(w1);
        break;
    case 3:
        v = (*(u16 *)(o + 0x16))++;
        if (*(u16 *)(o + 0x16) >= w1) *(u16 *)(o + 0x16) = 0;
        break;
    }
    s.y = (v << 16) / w1;
    s.x = 0;
    s.z = 0;
    Mtx_BuildFromRotation(&s, &m1, r->f251);
    MTX_Concat44(&m1, &m2, &m2);
    Mtx_SetCurrent(&m2);
    s.y = 0;
    s.z = 0;
    s.x = w0;
    Mtx_TransformPoint(&s, o + 0x6c);
    vd = Curve_EvaluateVector((u8 *)r + 0x70, q);
    Vec3_AddTo(o + 0x6c, &vd);
    switch (r->a2) {
    case 0:
        Mtx_BuildFromRotation(&va, &m2, r->f251);
        break;
    case 1:
        Mtx_BuildFromRotation(&va, &m1, r->f251);
        MTX_Concat44(&m1, &m2, &m2);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(o + 0x11c);
        Mtx_BuildBasisFromXDirection(&m1, o + 0x11c, o + 0x12c);
        Mtx_BuildFromRotation(&va, &m2, (*(R **)(o + 0xec))->f251);
        MTX_Concat44(&m2, &m1, &m2);
        break;
    }
    *(M4 *)(o + 0x2c) = m2;
    EfxNodeResource_ApplyAttachmentTransform(o);
    Mtx_SetCurrent(o + 0x2c);
    if (r->b5) {
        s.x = 0x1000;
        s.y = 0;
        s.z = 0;
        Mtx_TransformPoint(&s, o + 0x7c);
        Vec3_NormalizeWithZeroW(o + 0x7c);
        Vec3_MultiplyFx32InPlace(o + 0x7c, w4);
    } else {
        s.x = w4;
        s.y = 0;
        s.z = 0;
        Mtx_TransformPoint(&s, o + 0x7c);
    }
}
