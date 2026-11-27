#include "types.h"
typedef struct { u32 w[4]; } EfxSpriteCurveVectorCarrier;
extern void Curve_EvaluateVector(void *vectorOut, void *vectorChannel, s32 evaluationIndex);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationIndex);
extern s32 Curve_EvaluateColorChannels(void *colorChannels, s32 evaluationIndex);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Vec3_MultiplyComponentsFx32InPlace(void *vector, void *componentFactorsFx12);
extern void Color_MultiplyRgbaBytes(void *colorOut, void *leftColor, void *rightColor);
extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrixOut, s32 rotationOrder);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void MTX_ScaleApply44(void *sourceMatrix, void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void EfxNode_ProcessActivationSlots(s32 activationMode, void *elementState);

typedef struct {
    u8 p0[0x30]; u8 p30[0x48 - 0x30];
    u8 rotationOrder; u8 f49_p : 2; u8 multiplyBaseScale : 1; u8 addBaseRotation : 1; u8 f49_x : 1; u8 f49_a : 3;
    u8 f4a[4]; u8 usePositionOffsetCurve;
} EfxSpriteCurveResourceFlagsView;

typedef struct {
    u8 p0[0x8]; u8 *transformMatrix; u8 p9[0x10 - 0xc]; u8 *elementResource;
    u8 p14[0x28 - 0x14]; s32 evaluationIndex;
} EfxSpriteCurveElementPrefixView;

void EfxElement_UpdateSpriteCurvesAndTransform(u8 *element)
{
    EfxSpriteCurveVectorCarrier positionOffsetSample, rotationSample, scaleSample;
    u8 *elementResource = *(u8 **)(element + 0x10);
    s32 colorEvaluationIndex, c;
    volatile s32 evaluatedColorSnapshot;
    if (*(u8 *)(elementResource + 0x4e) == 0) {
        *(EfxSpriteCurveVectorCarrier *)(element + 0x238) = *(EfxSpriteCurveVectorCarrier *)(element + 0x40);
    } else {
        Curve_EvaluateVector(&positionOffsetSample, elementResource + 0x13c, *(s32 *)(element + 0x28));
        *(EfxSpriteCurveVectorCarrier *)(element + 0x238) = positionOffsetSample;
        Vec3_AddTo(element + 0x238, element + 0x40);
    }
    *(s32 *)(element + 0x24c) = Curve_EvaluateLinearIntegerChannel(elementResource + 0xfc, *(s32 *)(element + 0x28));
    colorEvaluationIndex = *(s32 *)(element + 0x28) - *(u16 *)(element + 0x254);
    if (colorEvaluationIndex < 0) colorEvaluationIndex = 0;
    c = Curve_EvaluateColorChannels(elementResource + 0x50, colorEvaluationIndex);
    *(s32 *)(element + 0x248) = c;
    evaluatedColorSnapshot = c;
    if (*(s32 *)(element + 0x1d0) != 0x10101010) {
        Color_MultiplyRgbaBytes(element + 0x248, element + 0x248, element + 0x1d0);
    }
    if (((EfxSpriteCurveResourceFlagsView *)elementResource)->f49_a != 0) {
        c = Curve_EvaluateLinearIntegerChannel(elementResource + 0x30, *(s32 *)(element + 0x28));
        if (c != 100) {
            element[0x24b] = (element[0x24b] * c) / 100;
        }
    }
    *(s32 *)(element + 0x1d4) = *(s32 *)(element + 0x248);
    if ((((u32)*(u16 *)(elementResource + 0x12c) << 26) >> 31) == 0) {
        Curve_EvaluateVector(&rotationSample, elementResource + 0x94, *(s32 *)(element + 0x28));
        *(EfxSpriteCurveVectorCarrier *)(element + 0xf0) = rotationSample;
        if (((EfxSpriteCurveResourceFlagsView *)elementResource)->addBaseRotation) {
            Vec3_AddTo(element + 0xf0, element + 0xc0);
        }
    }
    if (element[0x25d] == 1) {
        s32 originalRotationZ = *(s32 *)(element + 0xf8); *(s32 *)(element + 0xf8) = -originalRotationZ; *(s32 *)(element + 0xf8) += 0xff; *(s32 *)(element + 0xf8) += 0x7f00;
    }
    Curve_EvaluateVector(&scaleSample, elementResource + 0xc8, *(s32 *)(element + 0x28));
    *(EfxSpriteCurveVectorCarrier *)(element + 0x100) = scaleSample;
    if (((EfxSpriteCurveResourceFlagsView *)elementResource)->multiplyBaseScale) {
        Vec3_MultiplyComponentsFx32InPlace(element + 0x100, element + 0xe0);
    }
    Mtx_BuildFromRotation(element + 0xf0, element + 0x1f8, elementResource[0x48]);
    if (*(u8 **)(element + 8)) {
        Mtx_SetCurrent(*(u8 **)(element + 8));
        Mtx_TransformPoint(element + 0x238, element + 0x238);
        MTX_Concat44(element + 0x1f8, *(u8 **)(element + 8) + 0x40, element + 0x1f8);
    }
    MTX_ScaleApply44(element + 0x1f8, element + 0x1f8, *(s32 *)(element + 0x100), *(s32 *)(element + 0x104), *(s32 *)(element + 0x108));
    *(EfxSpriteCurveVectorCarrier *)(element + 0x228) = *(EfxSpriteCurveVectorCarrier *)(element + 0x238);
    *(s32 *)(element + 0x234) = 0x1000;
    *(EfxSpriteCurveVectorCarrier *)(element + 0x60) = *(EfxSpriteCurveVectorCarrier *)(element + 0x50);
    *(EfxSpriteCurveVectorCarrier *)(element + 0x50) = *(EfxSpriteCurveVectorCarrier *)(element + 0x238);
    EfxNode_ProcessActivationSlots(2, element);
}
