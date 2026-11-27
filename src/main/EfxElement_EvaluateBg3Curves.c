#include "types.h"

typedef struct V { s32 x, y, z, w; } V;
typedef struct K { u8 pad[0x49]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; } K;
extern V Curve_EvaluateVector(void *k, s32 n);
extern void Vec3_AddTo(void *a, void *b);
extern void Vec3_MultiplyComponentsFx32InPlace(void *a, void *b);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(void *a, void *b);
extern s32 Curve_EvaluateLinearIntegerChannel(void *a, s32 b);
extern s32 Curve_EvaluateColorChannels(void *a, s32 b);
extern void Color_MultiplyRgbaBytes(void *a, void *b, void *c);
extern void EfxElement_ModulateAndQueueBgPalette(void *a, void *b);
extern void EfxNode_ProcessActivationSlots(s32 a, void *o);

void EfxElement_EvaluateBg3Curves(u8 *o)
{
    V va;
    V vb;
    V vc;
    volatile s32 t;
    u8 *k = *(u8 **)(o + 0x10);
    s32 r;

    va = Curve_EvaluateVector(k + 0x94, *(s32 *)(o + 0x28));
    *(V *)(o + 0x1f8) = va;
    Vec3_AddTo(o + 0x1f8, o + 0x40);
    if (*(u32 *)(o + 8) != 0) {
        Mtx_SetCurrent(*(void **)(o + 8));
        Mtx_TransformPoint(o + 0x1f8, o + 0x1f8);
    }
    *(V *)(o + 0x60) = *(V *)(o + 0x50);
    *(V *)(o + 0x50) = *(V *)(o + 0x1f8);
    vb = Curve_EvaluateVector(k + 0xc8, *(s32 *)(o + 0x28));
    *(V *)(o + 0xf0) = vb;
    if (((K *)k)->b3) Vec3_AddTo(o + 0xf0, o + 0xc0);
    vc = Curve_EvaluateVector(k + 0xfc, *(s32 *)(o + 0x28));
    *(V *)(o + 0x100) = vc;
    if (((K *)k)->b2) Vec3_MultiplyComponentsFx32InPlace(o + 0x100, o + 0xe0);
    r = Curve_EvaluateLinearIntegerChannel(k + 0x130, *(s32 *)(o + 0x28));
    *(s32 *)(o + 0x20c) = r;
    if (r < 0) {
        *(s32 *)(o + 0x20c) = 0;
    } else if (r > 0x10) {
        *(s32 *)(o + 0x20c) = 0x10;
    }
    r = Curve_EvaluateLinearIntegerChannel(k + 0x140, *(s32 *)(o + 0x28));
    *(s32 *)(o + 0x210) = r;
    if (r < 0) {
        *(s32 *)(o + 0x210) = 0;
    } else if (r > 0x10) {
        *(s32 *)(o + 0x210) = 0x10;
    }
    {
        u8 *p = *(u8 **)(k + 0x154);
        if (p != 0 && *(u16 *)(p + 0x18) == 8) {
            r = Curve_EvaluateColorChannels(k + 0x50, *(s32 *)(o + 0x28));
            *(s32 *)(o + 0x1d4) = r;
            t = r;
            if (*(s32 *)(o + 0x1d0) != 0x10101010) {
                Color_MultiplyRgbaBytes(o + 0x1d4, o + 0x1d4, o + 0x1d0);
            }
            EfxElement_ModulateAndQueueBgPalette(*(void **)(k + 0x154), o + 0x1d4);
        }
    }
    EfxNode_ProcessActivationSlots(2, o);
}
