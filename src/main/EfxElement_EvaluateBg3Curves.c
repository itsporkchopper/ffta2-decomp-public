#include "types.h"

typedef struct EfxBg3CurveVectorCarrier { s32 x, y, z, w; } EfxBg3CurveVectorCarrier;
typedef struct EfxBg3CurveResourceFlagsView { u8 pad[0x49]; u8 b0 : 1; u8 b1 : 1; u8 multiplyBaseScale : 1; u8 addBaseRotation : 1; } EfxBg3CurveResourceFlagsView;
extern EfxBg3CurveVectorCarrier Curve_EvaluateVector(void *vectorChannel, s32 evaluationIndex);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Vec3_MultiplyComponentsFx32InPlace(void *vector, void *componentFactorsFx12);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationIndex);
extern s32 Curve_EvaluateColorChannels(void *colorChannels, s32 evaluationIndex);
extern void Color_MultiplyRgbaBytes(void *colorOut, void *leftColor, void *rightColor);
extern void EfxElement_ModulateAndQueueBgPalette(void *bg3Resource, void *rgbModulation);
extern void EfxNode_ProcessActivationSlots(s32 activationMode, void *element);

void EfxElement_EvaluateBg3Curves(u8 *element)
{
    EfxBg3CurveVectorCarrier positionSample;
    EfxBg3CurveVectorCarrier rotationSample;
    EfxBg3CurveVectorCarrier scaleSample;
    volatile s32 colorEvaluationSnapshot;
    u8 *elementResource = *(u8 **)(element + 0x10);
    s32 r;

    positionSample = Curve_EvaluateVector(elementResource + 0x94, *(s32 *)(element + 0x28));
    *(EfxBg3CurveVectorCarrier *)(element + 0x1f8) = positionSample;
    Vec3_AddTo(element + 0x1f8, element + 0x40);
    if (*(u32 *)(element + 8) != 0) {
        Mtx_SetCurrent(*(void **)(element + 8));
        Mtx_TransformPoint(element + 0x1f8, element + 0x1f8);
    }
    *(EfxBg3CurveVectorCarrier *)(element + 0x60) = *(EfxBg3CurveVectorCarrier *)(element + 0x50);
    *(EfxBg3CurveVectorCarrier *)(element + 0x50) = *(EfxBg3CurveVectorCarrier *)(element + 0x1f8);
    rotationSample = Curve_EvaluateVector(elementResource + 0xc8, *(s32 *)(element + 0x28));
    *(EfxBg3CurveVectorCarrier *)(element + 0xf0) = rotationSample;
    if (((EfxBg3CurveResourceFlagsView *)elementResource)->addBaseRotation) Vec3_AddTo(element + 0xf0, element + 0xc0);
    scaleSample = Curve_EvaluateVector(elementResource + 0xfc, *(s32 *)(element + 0x28));
    *(EfxBg3CurveVectorCarrier *)(element + 0x100) = scaleSample;
    if (((EfxBg3CurveResourceFlagsView *)elementResource)->multiplyBaseScale) Vec3_MultiplyComponentsFx32InPlace(element + 0x100, element + 0xe0);
    r = Curve_EvaluateLinearIntegerChannel(elementResource + 0x130, *(s32 *)(element + 0x28));
    *(s32 *)(element + 0x20c) = r;
    if (r < 0) {
        *(s32 *)(element + 0x20c) = 0;
    } else if (r > 0x10) {
        *(s32 *)(element + 0x20c) = 0x10;
    }
    r = Curve_EvaluateLinearIntegerChannel(elementResource + 0x140, *(s32 *)(element + 0x28));
    *(s32 *)(element + 0x210) = r;
    if (r < 0) {
        *(s32 *)(element + 0x210) = 0;
    } else if (r > 0x10) {
        *(s32 *)(element + 0x210) = 0x10;
    }
    {
        u8 *bg3Resource = *(u8 **)(elementResource + 0x154);
        if (bg3Resource != 0 && *(u16 *)(bg3Resource + 0x18) == 8) {
            r = Curve_EvaluateColorChannels(elementResource + 0x50, *(s32 *)(element + 0x28));
            *(s32 *)(element + 0x1d4) = r;
            colorEvaluationSnapshot = r;
            if (*(s32 *)(element + 0x1d0) != 0x10101010) {
                Color_MultiplyRgbaBytes(element + 0x1d4, element + 0x1d4, element + 0x1d0);
            }
            EfxElement_ModulateAndQueueBgPalette(*(void **)(elementResource + 0x154), element + 0x1d4);
        }
    }
    EfxNode_ProcessActivationSlots(2, element);
}
