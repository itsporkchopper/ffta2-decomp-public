#include "types.h"
#include "efx_element.h"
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

void EfxElement_UpdateSpriteCurvesAndTransform(EfxSpriteElement *element)
{
    EfxElementVec4 positionOffsetSample, rotationSample, scaleSample;
    EfxSpriteElementResource *elementResource = (EfxSpriteElementResource *)element->base.elementResource;
    s32 colorEvaluationIndex, c;
    volatile s32 evaluatedColorSnapshot;
    if (elementResource->base.usePositionCurve == 0) {
        element->drawPosition = element->base.localPosition;
    } else {
        positionOffsetSample = Curve_EvaluateVector(&elementResource->position, element->base.evaluationIndex);
        element->drawPosition = positionOffsetSample;
        Vec3_AddTo(&element->drawPosition, &element->base.localPosition);
    }
    element->drawSortDepthBias = Curve_EvaluateLinearIntegerChannel(&elementResource->drawSortDepthBias, element->base.evaluationIndex);
    colorEvaluationIndex = element->base.evaluationIndex - element->colorCurveIndexOffset;
    if (colorEvaluationIndex < 0) colorEvaluationIndex = 0;
    c = Curve_EvaluateColorChannels(&elementResource->color, colorEvaluationIndex);
    element->color.rgba = c;
    evaluatedColorSnapshot = c;
    if (element->base.colorModulation.rgba != 0x10101010) {
        Color_MultiplyRgbaBytes(&element->color, &element->color, &element->base.colorModulation);
    }
    if (elementResource->base.drawControlCode != 0) {
        c = Curve_EvaluateLinearIntegerChannel(&elementResource->base.drawControlValue, element->base.evaluationIndex);
        if (c != 100) {
            element->color.channels[3] = (element->color.channels[3] * c) / 100;
        }
    }
    element->base.drawColor.rgba = element->color.rgba;
    if (elementResource->alignRotationToMotion == 0) {
        rotationSample = Curve_EvaluateVector(&elementResource->rotation, element->base.evaluationIndex);
        element->base.rotation = rotationSample;
        if (elementResource->base.addBaseRotation) {
            Vec3_AddTo(&element->base.rotation, &element->base.baseRotation);
        }
    }
    if (element->textureXFlipEnabled == 1) {
        s32 originalRotationZ = element->base.rotation.z; element->base.rotation.z = -originalRotationZ; element->base.rotation.z += 0xff; element->base.rotation.z += 0x7f00;
    }
    scaleSample = Curve_EvaluateVector(&elementResource->scale, element->base.evaluationIndex);
    element->base.scale = scaleSample;
    if (elementResource->base.multiplyBaseScale) {
        Vec3_MultiplyComponentsFx32InPlace(&element->base.scale, &element->base.baseScale);
    }
    Mtx_BuildFromRotation(&element->base.rotation, &element->drawMatrix, elementResource->base.rotationOrder);
    if (element->base.transformMatrix) {
        Mtx_SetCurrent(element->base.transformMatrix);
        Mtx_TransformPoint(&element->drawPosition, &element->drawPosition);
        MTX_Concat44(&element->drawMatrix, element->base.transformMatrix + 0x40, &element->drawMatrix);
    }
    MTX_ScaleApply44(&element->drawMatrix, &element->drawMatrix, element->base.scale.x, element->base.scale.y, element->base.scale.z);
    element->drawMatrix.rows[3] = element->drawPosition;
    element->drawMatrix.rows[3].w = 0x1000;
    element->base.previousPosition = element->base.currentPosition;
    element->base.currentPosition = element->drawPosition;
    EfxNode_ProcessActivationSlots(2, &element->base);
}
