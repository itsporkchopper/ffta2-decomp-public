#include "types.h"

typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;
typedef struct { u8 r, g, b, a; } Col;

extern V16 Curve_EvaluateVector(void *, s32);
extern void Vec3_AddTo(void *, void *);
extern void Vec3_MultiplyComponentsFx32InPlace(void *, void *);
extern void Mtx_SetCurrent(void);
extern void Mtx_TransformPoint(void *, void *);
extern u32 Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, s32);
extern void G3X_SetClearColor(u32, s32, s32, s32, s32);
extern void DualScreen3D_SetTransform(V12, V12, V12);
extern void DualScreen3D_SetSortDepthOffset(s32);
extern void DualScreen3D_SetColorAndAlpha(u32, u32, u32, u32);
extern void DualScreen3D_SetCaptureBlendCoefficients(s32, s32);
extern void EfxNode_ProcessActivationSlots(s32, void *);

typedef struct { u32 b0 : 1; } F1;
typedef struct { u8 pad[0x49]; u8 f49_0 : 1; u8 f49_1 : 1; u8 f49_2 : 1; u8 f49_3 : 1; } T;

void EfxElement_UpdateDualScreen3DState(u8 *s)
{
    u8 *c = *(u8 **)(s + 0x10);
    V12 v1, v2, v3;
    V16 a, b, d;
    u32 w1c;
    volatile u32 d18, d14;
    u32 r1, r2;
    a = Curve_EvaluateVector(c + 0x10c, *(s32 *)(s + 0x28));
    *(V16 *)(s + 0x1f8) = a;
    Vec3_AddTo(s + 0x1f8, s + 0x40);
    if (*(s32 *)(s + 8) != 0) {
        Mtx_SetCurrent();
        Mtx_TransformPoint(s + 0x1f8, s + 0x1f8);
    }
    *(V16 *)(s + 0x60) = *(V16 *)(s + 0x50);
    *(V16 *)(s + 0x50) = *(V16 *)(s + 0x1f8);
    b = Curve_EvaluateVector(c + 0x94, *(s32 *)(s + 0x28));
    *(V16 *)(s + 0xf0) = b;
    if (((T *)c)->f49_3) Vec3_AddTo(s + 0xf0, s + 0xc0);
    d = Curve_EvaluateVector(c + 0xc8, *(s32 *)(s + 0x28));
    *(V16 *)(s + 0x100) = d;
    if (((T *)c)->f49_2) Vec3_MultiplyComponentsFx32InPlace(s + 0x100, s + 0xe0);
    r1 = Curve_EvaluateColorChannels(c + 0x50, *(s32 *)(s + 0x28));
    *(u32 *)(s + 0x1d4) = r1;
    d18 = r1;
    if (*(u32 *)(s + 0x1d0) != 0x10101010) {
        Color_MultiplyRgbaBytes(s + 0x1d4, s + 0x1d4, s + 0x1d0);
    }
    *(s32 *)(s + 0x208) = Curve_EvaluateLinearIntegerChannel(c + 0xfc, *(s32 *)(s + 0x28));
    *(s32 *)(s + 0x20c) = Curve_EvaluateLinearIntegerChannel(c + 0x140, *(s32 *)(s + 0x28));
    *(s32 *)(s + 0x210) = Curve_EvaluateLinearIntegerChannel(c + 0x150, *(s32 *)(s + 0x28));
    if (!((F1 *)(c + 0x1a4))->b0) {
        r2 = Curve_EvaluateColorChannels(c + 0x160, *(s32 *)(s + 0x28));
        w1c = r2;
        d14 = r2;
        G3X_SetClearColor((u16)(((u8 *)&w1c)[0] | (((u8 *)&w1c)[1] << 5) | (((u8 *)&w1c)[2] << 10)), 0x1f, 0x7fff, 0x3f, 0);
        v1.x = *(s32 *)(s + 0x1f8); v1.y = *(s32 *)(s + 0x1fc); v1.z = *(s32 *)(s + 0x200);
        v2.x = *(s32 *)(s + 0xf0); v2.y = *(s32 *)(s + 0xf4); v2.z = *(s32 *)(s + 0xf8);
        v3.x = *(s32 *)(s + 0x100); v3.y = *(s32 *)(s + 0x104); v3.z = *(s32 *)(s + 0x108);
        DualScreen3D_SetTransform(v1, v2, v3);
        DualScreen3D_SetSortDepthOffset(*(s32 *)(s + 0x208));
        DualScreen3D_SetColorAndAlpha(s[0x1d4], s[0x1d5], s[0x1d6], s[0x1d7]);
        DualScreen3D_SetCaptureBlendCoefficients(*(s32 *)(s + 0x20c) & 0xff, *(s32 *)(s + 0x210) & 0xff);
    }
    EfxNode_ProcessActivationSlots(2, s);
}
