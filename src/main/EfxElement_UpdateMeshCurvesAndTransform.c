#include "types.h"
typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;
typedef struct {
    u8 pad0[0x48]; u8 f48;
    u8 f49_a : 2; u8 f49_b : 1; u8 f49_c : 1;
    u8 pad49 : 4;
    u8 f4a_a : 2; u8 f4a_m : 3; u8 pad4a : 3;
    u8 f4b_a : 1; u8 f4b_b : 1;
} Q;
typedef struct { u8 pad0[8]; u8 *f8; u8 pad1[4]; Q *q; } O;
typedef struct { s32 s4; V16 v8; V16 v18; V16 v28; M64 m38; } W;
extern void Curve_EvaluateVector(void *out, void *in, s32 s);
extern void Vec3_AddTo(void *a, void *b);
extern void Vec3_MultiplyComponentsFx32InPlace(void *a, void *b);
extern s32 Curve_EvaluateLinearIntegerChannel(void *p, s32 n);
extern s32 Curve_EvaluateColorChannels(void *p, s32 n);
extern void Color_MultiplyRgbaBytes(void *a, void *b, void *c);
extern void Mtx_BuildFromRotation(void *a, void *b, s32 c);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(void *a, void *b);
extern void MTX_Concat44(void *a, void *b, void *c);
extern void MTX_ScaleApply44(void *a, void *b, s32 c, s32 d, s32 e);
extern void EfxElement_BuildMotionAlignmentMatrix(void *ret, void *o);
extern void EfxElement_BuildMotionAlignmentMatrixFromPositions(void *ret, void *o, void *b, void *a);
extern void EfxNode_ProcessActivationSlots(s32 a, void *o);

#define F(T, off) (*(T *)((u8 *)o + (off)))
#define S(off) F(s32, off)

void EfxElement_UpdateMeshCurvesAndTransform(O *o)
{
    W w;
    Q *q = o->q;
    s32 r;
    s32 k;
    Curve_EvaluateVector(&w.v28, (u8 *)q + 0x94, S(0x28));
    F(V16, 0xf0) = w.v28;
    if (q->f49_c) Vec3_AddTo((u8 *)o + 0xf0, (u8 *)o + 0xc0);
    Curve_EvaluateVector(&w.v18, (u8 *)q + 0xc8, S(0x28));
    F(V16, 0x100) = w.v18;
    if (o->q->f49_b) Vec3_MultiplyComponentsFx32InPlace((u8 *)o + 0x100, (u8 *)o + 0xe0);
    Curve_EvaluateVector(&w.v8, (u8 *)q + 0xfc, S(0x28));
    F(V16, 0x1f8) = w.v8;
    S(0x24c) = Curve_EvaluateLinearIntegerChannel((u8 *)q + 0x140, S(0x28));
    r = Curve_EvaluateColorChannels((u8 *)q + 0x50, S(0x28));
    S(0x208) = r;
    k = S(0x1d0);
    w.s4 = r;
    if (k != 0x10101010) Color_MultiplyRgbaBytes((u8 *)o + 0x208, (u8 *)o + 0x208, (u8 *)o + 0x1d0);
    r = Curve_EvaluateLinearIntegerChannel((u8 *)q + 0x30, S(0x28));
    if (r != 100) F(u8, 0x20b) = F(u8, 0x20b) * r / 100;
    S(0x1d4) = S(0x208);
    Mtx_BuildFromRotation((u8 *)o + 0xf0, (u8 *)o + 0x20c, q->f48);
    Vec3_AddTo((u8 *)o + 0x1f8, (u8 *)o + 0x40);
    F(V16, 0x80) = F(V16, 0x70);
    F(V16, 0x70) = F(V16, 0x1f8);
    if (o->f8 != 0) {
        Mtx_SetCurrent(o->f8);
        Mtx_TransformPoint((u8 *)o + 0x1f8, (u8 *)o + 0x1f8);
        if (q->f4a_m == 0) MTX_Concat44((u8 *)o + 0x20c, o->f8 + 0x40, (u8 *)o + 0x20c);
    }
    F(V16, 0x60) = F(V16, 0x50);
    F(V16, 0x50) = F(V16, 0x1f8);
    switch (q->f4a_m) {
    case 3:
        EfxElement_BuildMotionAlignmentMatrix(&w.m38, o);
        MTX_Concat44((u8 *)o + 0x20c, &w.m38, (u8 *)o + 0x20c);
        break;
    case 6:
        EfxElement_BuildMotionAlignmentMatrixFromPositions(&w.m38, o, (u8 *)o + 0x80, (u8 *)o + 0x70);
        MTX_Concat44((u8 *)o + 0x20c, &w.m38, (u8 *)o + 0x20c);
        break;
    }
    if (!q->f4b_b) MTX_ScaleApply44((u8 *)o + 0x20c, (u8 *)o + 0x20c, S(0x100), S(0x104), S(0x108));
    F(V16, 0x23c) = F(V16, 0x1f8);
    S(0x248) = 0x1000;
    EfxNode_ProcessActivationSlots(2, o);
}
