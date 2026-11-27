#include "types.h"

typedef struct { s32 x, y, z, w; } EfxDualScreenCurveVectorCarrier;
typedef struct { s32 x, y, z; } EfxDualScreenTransformVector3;
typedef struct { u8 r, g, b, a; } Col;

extern EfxDualScreenCurveVectorCarrier Curve_EvaluateVector(void *, s32);
extern void Vec3_AddTo(void *, void *);
extern void Vec3_MultiplyComponentsFx32InPlace(void *, void *);
extern void Mtx_SetCurrent(void);
extern void Mtx_TransformPoint(void *, void *);
extern u32 Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, s32);
extern void G3X_SetClearColor(u32, s32, s32, s32, s32);
extern void DualScreen3D_SetTransform(EfxDualScreenTransformVector3, EfxDualScreenTransformVector3, EfxDualScreenTransformVector3);
extern void DualScreen3D_SetSortDepthOffset(s32);
extern void DualScreen3D_SetColorAndAlpha(u32, u32, u32, u32);
extern void DualScreen3D_SetCaptureBlendCoefficients(s32, s32);
extern void EfxNode_ProcessActivationSlots(s32, void *);

typedef struct { u32 skipDualScreenStateApplication : 1; } EfxDualScreenResourceOutputGateView;
typedef struct { u8 pad[0x49]; u8 f49_0 : 1; u8 f49_1 : 1; u8 multiplyBaseScale : 1; u8 addBaseRotation : 1; } EfxDualScreenResourceTransformFlagsView;

void EfxElement_UpdateDualScreen3DState(u8 *element)
{
    u8 *elementResource = *(u8 **)(element + 0x10);
    EfxDualScreenTransformVector3 translation, rotationAngles, scaleFactors;
    EfxDualScreenCurveVectorCarrier positionSample, rotationSample, scaleSample;
    u32 clearColorRgba;
    volatile u32 colorEvaluationSnapshot, clearColorEvaluationSnapshot;
    u32 evaluatedColorRgba, evaluatedClearColorRgba;
    positionSample = Curve_EvaluateVector(elementResource + 0x10c, *(s32 *)(element + 0x28));
    *(EfxDualScreenCurveVectorCarrier *)(element + 0x1f8) = positionSample;
    Vec3_AddTo(element + 0x1f8, element + 0x40);
    if (*(s32 *)(element + 8) != 0) {
        Mtx_SetCurrent();
        Mtx_TransformPoint(element + 0x1f8, element + 0x1f8);
    }
    *(EfxDualScreenCurveVectorCarrier *)(element + 0x60) = *(EfxDualScreenCurveVectorCarrier *)(element + 0x50);
    *(EfxDualScreenCurveVectorCarrier *)(element + 0x50) = *(EfxDualScreenCurveVectorCarrier *)(element + 0x1f8);
    rotationSample = Curve_EvaluateVector(elementResource + 0x94, *(s32 *)(element + 0x28));
    *(EfxDualScreenCurveVectorCarrier *)(element + 0xf0) = rotationSample;
    if (((EfxDualScreenResourceTransformFlagsView *)elementResource)->addBaseRotation) Vec3_AddTo(element + 0xf0, element + 0xc0);
    scaleSample = Curve_EvaluateVector(elementResource + 0xc8, *(s32 *)(element + 0x28));
    *(EfxDualScreenCurveVectorCarrier *)(element + 0x100) = scaleSample;
    if (((EfxDualScreenResourceTransformFlagsView *)elementResource)->multiplyBaseScale) Vec3_MultiplyComponentsFx32InPlace(element + 0x100, element + 0xe0);
    evaluatedColorRgba = Curve_EvaluateColorChannels(elementResource + 0x50, *(s32 *)(element + 0x28));
    *(u32 *)(element + 0x1d4) = evaluatedColorRgba;
    colorEvaluationSnapshot = evaluatedColorRgba;
    if (*(u32 *)(element + 0x1d0) != 0x10101010) {
        Color_MultiplyRgbaBytes(element + 0x1d4, element + 0x1d4, element + 0x1d0);
    }
    *(s32 *)(element + 0x208) = Curve_EvaluateLinearIntegerChannel(elementResource + 0xfc, *(s32 *)(element + 0x28));
    *(s32 *)(element + 0x20c) = Curve_EvaluateLinearIntegerChannel(elementResource + 0x140, *(s32 *)(element + 0x28));
    *(s32 *)(element + 0x210) = Curve_EvaluateLinearIntegerChannel(elementResource + 0x150, *(s32 *)(element + 0x28));
    if (!((EfxDualScreenResourceOutputGateView *)(elementResource + 0x1a4))->skipDualScreenStateApplication) {
        evaluatedClearColorRgba = Curve_EvaluateColorChannels(elementResource + 0x160, *(s32 *)(element + 0x28));
        clearColorRgba = evaluatedClearColorRgba;
        clearColorEvaluationSnapshot = evaluatedClearColorRgba;
        G3X_SetClearColor((u16)(((u8 *)&clearColorRgba)[0] | (((u8 *)&clearColorRgba)[1] << 5) | (((u8 *)&clearColorRgba)[2] << 10)), 0x1f, 0x7fff, 0x3f, 0);
        translation.x = *(s32 *)(element + 0x1f8); translation.y = *(s32 *)(element + 0x1fc); translation.z = *(s32 *)(element + 0x200);
        rotationAngles.x = *(s32 *)(element + 0xf0); rotationAngles.y = *(s32 *)(element + 0xf4); rotationAngles.z = *(s32 *)(element + 0xf8);
        scaleFactors.x = *(s32 *)(element + 0x100); scaleFactors.y = *(s32 *)(element + 0x104); scaleFactors.z = *(s32 *)(element + 0x108);
        DualScreen3D_SetTransform(translation, rotationAngles, scaleFactors);
        DualScreen3D_SetSortDepthOffset(*(s32 *)(element + 0x208));
        DualScreen3D_SetColorAndAlpha(element[0x1d4], element[0x1d5], element[0x1d6], element[0x1d7]);
        DualScreen3D_SetCaptureBlendCoefficients(*(s32 *)(element + 0x20c) & 0xff, *(s32 *)(element + 0x210) & 0xff);
    }
    EfxNode_ProcessActivationSlots(2, element);
}
