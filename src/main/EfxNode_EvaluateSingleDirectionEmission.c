#include "types.h"

extern void Curve_EvaluateVector(void *out, void *in, s32 s);
extern s32 Curve_EvaluateChannel(void *in, s32 s);
extern void Vec3_AddTo(void *a, void *b);
extern void Mtx_BuildFromRotation(void *a, void *b, s32 c);
extern void Mtx_BuildBasisFromXDirection(void *a, void *b, void *c);
extern void Vec3_NormalizeWithZeroW(void *a);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(void *a, void *b);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 b);
extern void MTX_Concat44(void *a, void *b, void *c);
extern void EfxNodeResource_ApplyAttachmentTransform(void *o);

typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;

typedef struct {
    u8 pad0[0x251]; u8 f251;
    u8 pad1[0x264 - 0x252];
    u8 f264_a : 2; u8 f264_b : 2; u8 f264_c : 2; u8 f264_d : 2;
    u8 f265_a : 5; u8 f265_f : 1;
} Q;

typedef struct {
    u8 pad0[0x2c]; M64 m2c;
    u8 pad1[0x6c - 0x6c]; 
} Dummy;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 f1f2_f : 1; } G;
extern G *gEfxCurrentInstance;

typedef struct {
    V16 a0;
    M64 b10;
    M64 b50;
    s32 v90[4];
    V16 va0;
} W;

void EfxNode_EvaluateSingleDirectionEmission(u8 *o, s32 a)
{
    W w;
    Q *q = *(Q **)(o + 0xec);
    s32 s = a >> 12;
    s32 r5;
    Curve_EvaluateVector(&w.a0, (u8 *)q + 0x70, s);
    *(V16 *)(o + 0x6c) = w.a0;
    r5 = Curve_EvaluateChannel((u8 *)q + 0x60, s);
    Curve_EvaluateVector(&w.va0, (u8 *)q + 0xa4, s);
    if (gEfxCurrentInstance->f1f2_f) {
        Vec3_AddTo(&w.va0, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    Mtx_BuildFromRotation(&w.va0, &w.b50, q->f251);
    if (q->f264_d != 1 && q->f264_d != 2 && q->f264_d == 3) {
        Mtx_BuildBasisFromXDirection(&w.b10, o + 0x11c, o + 0x12c);
        MTX_Concat44(&w.b50, &w.b10, &w.b50);
    }
    if (q->f264_b != 0 && q->f264_b != 1 && q->f264_b == 2) {
        Vec3_NormalizeWithZeroW(o + 0x11c);
        Mtx_BuildBasisFromXDirection(&w.b10, o + 0x11c, o + 0x12c);
        Mtx_BuildFromRotation(&w.va0, &w.b50, (*(Q **)(o + 0xec))->f251);
        MTX_Concat44(&w.b50, &w.b10, &w.b50);
    }
    *(M64 *)(o + 0x2c) = w.b50;
    EfxNodeResource_ApplyAttachmentTransform(o);
    Mtx_SetCurrent(o + 0x2c);
    if (q->f265_f) {
        w.v90[0] = 0x1000;
        w.v90[1] = 0;
        w.v90[2] = 0;
        Mtx_TransformPoint(w.v90, o + 0x7c);
        Vec3_NormalizeWithZeroW(o + 0x7c);
        Vec3_MultiplyFx32InPlace(o + 0x7c, r5);
    } else {
        w.v90[0] = r5;
        w.v90[1] = 0;
        w.v90[2] = 0;
        Mtx_TransformPoint(w.v90, o + 0x7c);
    }
}
