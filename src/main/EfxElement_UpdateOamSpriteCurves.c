#include "types.h"

typedef struct { s32 x, y, z, w; } EfxOamCurveVectorCarrier;

typedef struct {
    u8 pad[0x14];
    u32 spriteFramesAddress;
} EfxOamCurveFrameTableView;

typedef struct {
    u8 pad[0x49];
    u8 : 2;
    u8 multiplyBaseScale : 1;
    u8 addBaseRotation : 1;
} EfxOamCurveCompositionFlagView;

typedef struct {
    u8 pad0[0x152 - 0x0];
    u8 oneBasedSpriteFrameIndex;
    u8 pad1[0x154 - 0x153];
    u8 *paletteResource;
    EfxOamCurveFrameTableView *oamSpriteResource;
} EfxOamCurveResourceAccessView;

typedef struct {
    u8 pad[0x8];
    u32 transformMatrixAddress;
    u8 padc[4];
    EfxOamCurveResourceAccessView *resourceParameters;
} EfxOamCurveElementAccessView;

typedef struct {
    u32 packedColorSampleCopy;
    EfxOamCurveVectorCarrier scaleSample;
    EfxOamCurveVectorCarrier rotationSample;
    EfxOamCurveVectorCarrier positionSample;
} EfxOamCurveWorkspace;

extern void Curve_EvaluateVector(EfxOamCurveVectorCarrier *out, void *vectorCurve, s32 evaluationIndex);
extern void Vec3_AddTo(void *destinationVector, void *addendVector);
extern void Vec3_MultiplyComponentsFx32InPlace(void *destinationVector, void *scaleVector);
extern void Mtx_SetCurrent(u32 matrixAddress);
extern void Mtx_TransformPoint(void *sourcePoint, void *transformedPointOut);
extern s32 Curve_EvaluateLinearIntegerChannel(void *integerChannel, s32 evaluationIndex);
extern u32 Curve_EvaluateColorChannels(void *colorChannels, s32 evaluationIndex);
extern void Color_MultiplyRgbaBytes(void *rgbaOut, void *leftRgba, void *rightRgba);
extern void Color_ModulateBgr555AndQueueTransfer(u8 *paletteResource, void *rgbModulation);
extern void EfxNode_ProcessActivationSlots(s32 activationPhase, void *element, u32 c);

void EfxElement_UpdateOamSpriteCurves(EfxOamCurveElementAccessView *element)
{
    EfxOamCurveResourceAccessView *resourceParameters;
    EfxOamCurveWorkspace curveWorkspace;
    u8 *elementBytes = (u8 *)element;
    resourceParameters = element->resourceParameters;
    Curve_EvaluateVector(&curveWorkspace.positionSample, (u8 *)resourceParameters + 0x94, *(s32 *)(elementBytes + 0x28));
    *(EfxOamCurveVectorCarrier *)(elementBytes + 0x1f8) = curveWorkspace.positionSample;
    Vec3_AddTo(elementBytes + 0x1f8, elementBytes + 0x40);
    if (element->transformMatrixAddress != 0) {
        Mtx_SetCurrent(element->transformMatrixAddress);
        Mtx_TransformPoint(elementBytes + 0x1f8, elementBytes + 0x1f8);
    }
    *(EfxOamCurveVectorCarrier *)(elementBytes + 0x60) = *(EfxOamCurveVectorCarrier *)(elementBytes + 0x50);
    *(EfxOamCurveVectorCarrier *)(elementBytes + 0x50) = *(EfxOamCurveVectorCarrier *)(elementBytes + 0x1f8);
    Curve_EvaluateVector(&curveWorkspace.rotationSample, (u8 *)resourceParameters + 0xc8, *(s32 *)(elementBytes + 0x28));
    *(EfxOamCurveVectorCarrier *)(elementBytes + 0xf0) = curveWorkspace.rotationSample;
    if (((EfxOamCurveCompositionFlagView *)resourceParameters)->addBaseRotation) {
        Vec3_AddTo(elementBytes + 0xf0, elementBytes + 0xc0);
    }
    Curve_EvaluateVector(&curveWorkspace.scaleSample, (u8 *)resourceParameters + 0xfc, *(s32 *)(elementBytes + 0x28));
    *(EfxOamCurveVectorCarrier *)(elementBytes + 0x100) = curveWorkspace.scaleSample;
    if (((EfxOamCurveCompositionFlagView *)resourceParameters)->multiplyBaseScale) {
        Vec3_MultiplyComponentsFx32InPlace(elementBytes + 0x100, elementBytes + 0xe0);
    }
    {
        s32 blendCoefficientASample = Curve_EvaluateLinearIntegerChannel((u8 *)resourceParameters + 0x130, *(s32 *)(elementBytes + 0x28));
        *(s32 *)(elementBytes + 0x210) = blendCoefficientASample;
        if (blendCoefficientASample < 0) {
            *(s32 *)(elementBytes + 0x210) = 0;
        } else if (blendCoefficientASample > 0x10) {
            *(s32 *)(elementBytes + 0x210) = 0x10;
        }
    }
    {
        s32 blendCoefficientBSample = Curve_EvaluateLinearIntegerChannel((u8 *)resourceParameters + 0x140, *(s32 *)(elementBytes + 0x28));
        *(s32 *)(elementBytes + 0x214) = blendCoefficientBSample;
        if (blendCoefficientBSample < 0) {
            *(s32 *)(elementBytes + 0x214) = 0;
        } else if (blendCoefficientBSample > 0x10) {
            *(s32 *)(elementBytes + 0x214) = 0x10;
        }
    }
    {
        u32 packedColorSample = Curve_EvaluateColorChannels((u8 *)resourceParameters + 0x50, *(s32 *)(elementBytes + 0x28));
        u32 baseColorModulation;
        *(u32 *)(elementBytes + 0x1d4) = packedColorSample;
        baseColorModulation = *(u32 *)(elementBytes + 0x1d0);
        curveWorkspace.packedColorSampleCopy = packedColorSample;
        if (baseColorModulation != 0x10101010) {
        Color_MultiplyRgbaBytes(elementBytes + 0x1d4, elementBytes + 0x1d4, elementBytes + 0x1d0);
    }
    }
    Color_ModulateBgr555AndQueueTransfer(resourceParameters->paletteResource, elementBytes + 0x1d4);
    *(u32 *)(elementBytes + 0x208) = resourceParameters->oamSpriteResource->spriteFramesAddress + (resourceParameters->oneBasedSpriteFrameIndex - 1) * 8;
    EfxNode_ProcessActivationSlots(2, element, *(u32 *)(elementBytes + 0x208));
}
