#include "types.h"
#include "efx_element.h"
extern void Vec3_AddTo(void *destination, void *addend);
extern void Vec3_MultiplyComponentsFx32InPlace(void *vector, void *componentFactorsFx12);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationIndex);
extern s32 Curve_EvaluateColorChannels(void *colorChannels, s32 evaluationIndex);
extern void Color_MultiplyRgbaBytes(void *colorOut, void *leftColor, void *rightColor);
extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrixOut, s32 rotationOrder);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void MTX_ScaleApply44(void *sourceMatrix, void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern EfxElementMatrix EfxElement_BuildMotionAlignmentMatrix(EfxElement *element);
extern EfxElementMatrix EfxElement_BuildMotionAlignmentMatrixFromPositions(EfxElement *element, EfxElementVec4 *previousPosition, EfxElementVec4 *currentPosition);

void EfxElement_UpdateMeshCurvesAndTransform(EfxMeshElement *element)
{
    EfxElementMatrix motionAlignmentMatrix;
    EfxElementVec4 rotationSample, scaleSample, positionSample;
    volatile s32 evaluatedColorSnapshot; /* Preserve the original stack store. */
    EfxMeshElementResource *elementResource = (EfxMeshElementResource *)element->base.elementResource;
    s32 r, colorModulationRgba;
    rotationSample = Curve_EvaluateVector(&elementResource->rotation, element->base.evaluationIndex);
    element->base.rotation = rotationSample;
    if (elementResource->base.addBaseRotation) Vec3_AddTo(&element->base.rotation, &element->base.baseRotation);
    scaleSample = Curve_EvaluateVector(&elementResource->scale, element->base.evaluationIndex);
    element->base.scale = scaleSample;
    if (element->base.elementResource->multiplyBaseScale) Vec3_MultiplyComponentsFx32InPlace(&element->base.scale, &element->base.baseScale);
    positionSample = Curve_EvaluateVector(&elementResource->position, element->base.evaluationIndex);
    element->drawPosition = positionSample;
    element->drawSortDepthBias = Curve_EvaluateLinearIntegerChannel(&elementResource->drawSortDepthBias, element->base.evaluationIndex);
    r = Curve_EvaluateColorChannels(&elementResource->color, element->base.evaluationIndex);
    element->color.rgba = r;
    colorModulationRgba = element->base.colorModulation.rgba;
    evaluatedColorSnapshot = r;
    if (colorModulationRgba != 0x10101010) Color_MultiplyRgbaBytes(&element->color, &element->color, &element->base.colorModulation);
    r = Curve_EvaluateLinearIntegerChannel(&elementResource->base.drawControlValue, element->base.evaluationIndex);
    if (r != 100) element->color.channels[3] = element->color.channels[3] * r / 100;
    element->base.drawColor.rgba = element->color.rgba;
    Mtx_BuildFromRotation(&element->base.rotation, &element->drawMatrix, elementResource->base.rotationOrder);
    Vec3_AddTo(&element->drawPosition, &element->base.localPosition);
    element->base.previousUntransformedPosition = element->base.untransformedPosition;
    element->base.untransformedPosition = element->drawPosition;
    if (element->base.transformMatrix != 0) {
        Mtx_SetCurrent(element->base.transformMatrix);
        Mtx_TransformPoint(&element->drawPosition, &element->drawPosition);
        if (elementResource->base.transformMode == 0) MTX_Concat44(&element->drawMatrix, element->base.transformMatrix + 0x40, &element->drawMatrix);
    }
    element->base.previousPosition = element->base.currentPosition;
    element->base.currentPosition = element->drawPosition;
    switch (elementResource->base.transformMode) {
    case 3:
        motionAlignmentMatrix = EfxElement_BuildMotionAlignmentMatrix(&element->base);
        MTX_Concat44(&element->drawMatrix, &motionAlignmentMatrix, &element->drawMatrix);
        break;
    case 6:
        motionAlignmentMatrix = EfxElement_BuildMotionAlignmentMatrixFromPositions(&element->base, &element->base.previousUntransformedPosition, &element->base.untransformedPosition);
        MTX_Concat44(&element->drawMatrix, &motionAlignmentMatrix, &element->drawMatrix);
        break;
    }
    if (!elementResource->base.skipMatrixScale) MTX_ScaleApply44(&element->drawMatrix, &element->drawMatrix, element->base.scale.x, element->base.scale.y, element->base.scale.z);
    element->drawMatrix.rows[3] = element->drawPosition;
    element->drawMatrix.rows[3].w = 0x1000;
    EfxNode_ProcessActivationSlots(2, &element->base);
}
