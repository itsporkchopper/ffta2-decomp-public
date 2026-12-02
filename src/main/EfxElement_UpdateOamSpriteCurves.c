#include "types.h"

typedef struct {
    u8 pad[0x14];
    u32 spriteFramesAddress;
} EfxOamCurveFrameTableView;

#include "efx_element.h"

extern void Vec3_AddTo(void *destinationVector, void *addendVector);
extern void Vec3_MultiplyComponentsFx32InPlace(void *destinationVector, void *scaleVector);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *transformedPointOut);
extern s32 Curve_EvaluateLinearIntegerChannel(void *integerChannel, s32 evaluationIndex);
extern u32 Curve_EvaluateColorChannels(void *colorChannels, s32 evaluationIndex);
extern void Color_MultiplyRgbaBytes(void *rgbaOut, void *leftRgba, void *rightRgba);
extern void Color_ModulateBgr555AndQueueTransfer(u8 *paletteResource, EfxElementRgba *rgbModulation);

void EfxElement_UpdateOamSpriteCurves(EfxOamSpriteElement *element)
{
    EfxOamSpriteElementResource *resourceParameters;
    EfxElementVec4 positionSample;
    EfxElementVec4 rotationSample;
    EfxElementVec4 scaleSample;
    volatile u32 packedColorSampleCopy; /* Preserve the original stack store. */
    resourceParameters = (EfxOamSpriteElementResource *)element->base.elementResource;
    positionSample = Curve_EvaluateVector(&resourceParameters->position, element->base.evaluationIndex);
    element->drawPosition = positionSample;
    Vec3_AddTo(&element->drawPosition, &element->base.localPosition);
    if (element->base.transformMatrix != 0) {
        Mtx_SetCurrent(element->base.transformMatrix);
        Mtx_TransformPoint(&element->drawPosition, &element->drawPosition);
    }
    element->base.previousPosition = element->base.currentPosition;
    element->base.currentPosition = element->drawPosition;
    rotationSample = Curve_EvaluateVector(&resourceParameters->rotation, element->base.evaluationIndex);
    element->base.rotation = rotationSample;
    if (resourceParameters->base.addBaseRotation) {
        Vec3_AddTo(&element->base.rotation, &element->base.baseRotation);
    }
    scaleSample = Curve_EvaluateVector(&resourceParameters->scale, element->base.evaluationIndex);
    element->base.scale = scaleSample;
    if (resourceParameters->base.multiplyBaseScale) {
        Vec3_MultiplyComponentsFx32InPlace(&element->base.scale, &element->base.baseScale);
    }
    {
        s32 blendCoefficientASample = Curve_EvaluateLinearIntegerChannel(&resourceParameters->blendCoefficientA, element->base.evaluationIndex);
        element->blendCoefficientA = blendCoefficientASample;
        if (blendCoefficientASample < 0) {
            element->blendCoefficientA = 0;
        } else if (blendCoefficientASample > 0x10) {
            element->blendCoefficientA = 0x10;
        }
    }
    {
        s32 blendCoefficientBSample = Curve_EvaluateLinearIntegerChannel(&resourceParameters->blendCoefficientB, element->base.evaluationIndex);
        element->blendCoefficientB = blendCoefficientBSample;
        if (blendCoefficientBSample < 0) {
            element->blendCoefficientB = 0;
        } else if (blendCoefficientBSample > 0x10) {
            element->blendCoefficientB = 0x10;
        }
    }
    {
        u32 packedColorSample = Curve_EvaluateColorChannels(&resourceParameters->color, element->base.evaluationIndex);
        u32 baseColorModulation;
        element->base.drawColor.rgba = packedColorSample;
        baseColorModulation = element->base.colorModulation.rgba;
        packedColorSampleCopy = packedColorSample;
        if (baseColorModulation != 0x10101010) {
        Color_MultiplyRgbaBytes(&element->base.drawColor, &element->base.drawColor, &element->base.colorModulation);
    }
    }
    Color_ModulateBgr555AndQueueTransfer(resourceParameters->paletteResource, &element->base.drawColor);
    element->spriteFrame = (u8 *)(((EfxOamCurveFrameTableView *)resourceParameters->oamSpriteResource)->spriteFramesAddress + (resourceParameters->frameNumber - 1) * 8);
    EfxNode_ProcessActivationSlots(2, &element->base);
}
