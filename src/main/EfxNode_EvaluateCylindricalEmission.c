#include "types.h"

extern void Curve_EvaluateVector(void *out, void *in, s32 s);
extern s32 Curve_EvaluateChannel(void *in, s32 s);
extern void Vec3_AddTo(void *a, void *b);
extern void Mtx_BuildFromRotation(void *a, void *b, s32 c);
extern void Mtx_BuildBasisFromYDirection(void *a, void *b, void *c);
extern void Mtx_BuildBasisFromXDirection(void *a, void *b, void *c);
extern void Vec3_NormalizeWithZeroW(void *a);
extern s32 Rand_NextBelow(s32 a);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(void *a, void *b);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 b);
extern void MTX_Concat44(void *a, void *b, void *c);
extern void MTX_ScaleApply44(void *a, void *b, s32 c, s32 d, s32 e);
extern void EfxNodeResource_ApplyAttachmentTransform(void *o);

typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;

typedef struct {
    u8 pad0[0x251]; u8 f251;
    u8 pad1[0x264 - 0x252];
    u8 f264_a : 2; u8 f264_b : 2; u8 f264_c : 2; u8 f264_d : 2;
    u8 f265_a : 5; u8 f265_f : 1; u8 f265_d : 2;
} Q;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 f1f2_f : 1; } G;
extern G *gEfxCurrentInstance;

typedef struct {
    M64 b4;
    M64 b44;
    V16 v84;
    V16 v94;
    s32 va4[4];
    V16 vb4;
    V16 vc4;
} W;

void EfxNode_EvaluateCylindricalEmission(u8 *o, s32 a)
{
    W w;
    Q *q;
    s32 r10;
    s32 r11;
    s32 r5;
    s32 r6;
    s32 r7;
    s32 s;
    q = *(Q **)(o + 0xec);
    s = a >> 12;
    Curve_EvaluateVector(&w.vb4, (u8 *)q + 0xa4, s);
    r11 = Curve_EvaluateChannel((u8 *)q + 0x27c, s);
    r5 = Curve_EvaluateChannel((u8 *)q + 0x28c, s);
    r6 = Curve_EvaluateChannel((u8 *)q + 0x29c, s);
    r7 = Curve_EvaluateChannel((u8 *)q + 0x2ac, s);
    Curve_EvaluateVector(&w.vc4, (u8 *)q + 0x2bc, s);
    if (gEfxCurrentInstance->f1f2_f) {
        Vec3_AddTo(&w.vb4, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    Curve_EvaluateVector(&w.v94, (u8 *)q + 0x2f0, s);
    r10 = Curve_EvaluateChannel((u8 *)q + 0x60, s);
    Mtx_BuildFromRotation(&w.vc4, &w.b44, q->f251);
    MTX_ScaleApply44(&w.b44, &w.b44, w.v94.w[0], w.v94.w[1], w.v94.w[2]);
    if (q->f264_d != 1 && q->f264_d != 2 && q->f264_d == 3) {
        Mtx_BuildBasisFromYDirection(&w.b4, o + 0x11c, o + 0x12c);
        MTX_Concat44(&w.b44, &w.b4, &w.b44);
    }
    if (r6 != 0) {
        w.va4[0] = 0;
        w.va4[1] = Rand_NextBelow(r6) - r6 / 2;
        w.va4[2] = 0;
        Mtx_BuildFromRotation(w.va4, &w.b4, q->f251);
        MTX_Concat44(&w.b4, &w.b44, &w.b44);
    }
    Mtx_SetCurrent(&w.b44);
    switch (q->f264_c) {
    case 0:
        r5 = Rand_NextBelow(r5);
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    switch (q->f265_d) {
    case 0:
        r7 = Rand_NextBelow(r7) - r7 / 2;
        break;
    case 1:
        r7 = Rand_NextBelow(r7) - r7;
        break;
    case 2:
        r7 = Rand_NextBelow(r7);
        break;
    }
    w.va4[0] = r11 + r5;
    w.va4[1] = r7;
    w.va4[2] = 0;
    Mtx_TransformPoint(w.va4, o + 0x6c);
    Curve_EvaluateVector(&w.v84, (u8 *)q + 0x70, s);
    Vec3_AddTo(o + 0x6c, &w.v84);
    switch (q->f264_b) {
    case 0:
        Mtx_BuildFromRotation(&w.vb4, &w.b44, q->f251);
        break;
    case 1:
        Mtx_BuildFromRotation(&w.vb4, &w.b4, q->f251);
        MTX_Concat44(&w.b4, &w.b44, &w.b44);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(o + 0x11c);
        Mtx_BuildBasisFromXDirection(&w.b4, o + 0x11c, o + 0x12c);
        Mtx_BuildFromRotation(&w.vb4, &w.b44, (*(Q **)(o + 0xec))->f251);
        MTX_Concat44(&w.b44, &w.b4, &w.b44);
        break;
    }
    *(M64 *)(o + 0x2c) = w.b44;
    EfxNodeResource_ApplyAttachmentTransform(o);
    Mtx_SetCurrent(o + 0x2c);
    if (q->f265_f) {
        w.va4[0] = 0x1000;
        w.va4[1] = 0;
        w.va4[2] = 0;
        Mtx_TransformPoint(w.va4, o + 0x7c);
        Vec3_NormalizeWithZeroW(o + 0x7c);
        Vec3_MultiplyFx32InPlace(o + 0x7c, r10);
    } else {
        w.va4[0] = r10;
        w.va4[1] = 0;
        w.va4[2] = 0;
        Mtx_TransformPoint(w.va4, o + 0x7c);
    }
}
