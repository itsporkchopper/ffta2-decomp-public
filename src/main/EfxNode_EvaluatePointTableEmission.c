#include "types.h"

typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;
typedef struct { u32 m[16]; } M4;

typedef struct { u8 pad0[0x14]; u16 f14; u8 pad16[0x20 - 0x16]; V16 *f20; } K;
typedef struct { u8 pad0[0x4a]; u8 f4a0 : 2; } H;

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

extern void MI_CpuCopy8(void *, void *, u32);
extern void MTX_Identity44_(void *);
extern u32 rand(void);
extern u32 FX_ModS32(u32, u32);

#pragma opt_propagation off
void EfxNode_EvaluatePointTableEmission(u8 *o, s32 t, s32 w)
{
    V16 vb;
    V16 va;
    V16 s;
    V16 b;
    V16 vc;
    V16 vd;
    M4 m2;
    M4 m1;
    /*S*/
    s32 idx;
    H *h;
    s32 w4;
    R *r;
    K *p1;
    K *p;
    u32 v;
    K *p2;
    K *n;
    s32 q;
    /*E*/

    r = *(R **)(o + 0xec);
    q = t >> 12;

    va = Curve_EvaluateVector((u8 *)r + 0xa4, q);
    vb = Curve_EvaluateVector((u8 *)r + 0x27c, q);
    if (gEfxCurrentInstance->f) {
        Vec3_AddTo(&va, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    vc = Curve_EvaluateVector((u8 *)r + 0x2b0, q);
    w4 = Curve_EvaluateChannel((u8 *)r + 0x60, q);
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
    Mtx_SetCurrent(&m2);
    idx = 0;
    p2 = 0;
    h = *(H **)(o + 0xf0);
    w = Curve_EvaluateChannel((u8 *)r + 0x2e4, q);
    if (w != 0) {
        p1 = ((K **)((u8 *)r + 0x324))[w];
        idx = w;
        if (p1 != 0) {
            n = ((K **)((u8 *)r + 0x324))[w + 1];
            if (n != 0) {
                w = w - idx;
                if (p1->f14 <= n->f14) p2 = n;
            }
        }
    }
    p = ((K **)((u8 *)r + 0x324))[idx];
    if (p == 0) {
        s.x = 0;
        s.y = 0;
        s.z = 0;
    } else {
        switch (r->a4) {
        case 0:
        case 1:
            return;
        case 2:
        default:
            v = FX_ModS32(rand(), p->f14);
            break;
        case 3:
            v = *(u16 *)(o + 0x16);
            *(u16 *)(o + 0x16) = v + 1;
            if (*(u16 *)(o + 0x16) >= p->f14) *(u16 *)(o + 0x16) = 0;
            break;
        }
        if (p2 != 0) {
            s = p->f20[v];
            b = p2->f20[v];
            Vec3_MultiplyFx32InPlace(&s, 0x1000 - w);
            Vec3_MultiplyFx32InPlace(&b, w);
            Vec3_AddTo(&s, &b);
        } else {
            s = p->f20[v];
        }
    }
    if (h->f4a0 != 0) {
        MI_CpuCopy8(&s, o + 0x6c, 0);
        MTX_Identity44_(&m2);
    } else {
        Mtx_TransformPoint(&s, o + 0x6c);
    }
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
    MI_CpuCopy8(&m2, o + 0x2c, 0x40);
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
