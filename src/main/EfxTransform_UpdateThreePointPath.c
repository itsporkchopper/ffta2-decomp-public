#include "efx_transform_attachment.h"

extern s32 Curve_EvaluateChannel(EfxCurve *channel, s32 evaluationIndex);
extern void Vec3_SubtractInPlace(void *destination, void *subtrahend);
extern void Vec3_MultiplyFx32InPlace(void *vector, s32 factorFx12);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Vec3_EvaluateQuadraticBSplineFx32(s32 parameterFx12, void *controlPoints, void *positionOut);
extern s32 Vec3_CalculateDistance(void *firstPoint, void *secondPoint);
extern s32 FX_Div(s32 numerator, s32 denominator);

s32 EfxTransform_UpdateThreePointPath(EfxThreePointPathTransformState *transform, s32 deltaFx12)
{
    EfxThreePointPathResourcePrefix *resource = (EfxThreePointPathResourcePrefix *)transform->attachments.base.resource;
    s32 startToControlDistance, controlToEndDistance, doubledPolylineLength, splineStartParameterFx12, splineEndParameterFx12, pathParameterFx12, segmentParameterFx12;
    EfxElementVec4 endPoint;
    EfxElementVec4 controlPoint;
    EfxElementVec4 startPoint;
    EfxElementVec4 position;
    if (EfxTransform_UpdateCurves(&transform->attachments.base, deltaFx12) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(&resource->attachments.firstAttachment, &transform->attachments.base,
            &transform->attachments.base.firstAttachment, &startPoint) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(&resource->attachments.secondAttachment, &transform->attachments.base,
            &transform->attachments.secondAttachment, &endPoint) == 0) return 0;
    if (resource->controlPoint.useInitialAngle) {
        EfxTransform_EvaluatePathControlPointWithAngle(&resource->controlPoint, transform->attachments.base.positionWhole, &startPoint, &endPoint, &controlPoint, transform->initialControlPointAngle);
    } else {
        EfxTransform_EvaluatePathControlPoint(&resource->controlPoint, transform->attachments.base.positionWhole, &startPoint, &endPoint, &controlPoint);
    }
    startToControlDistance = Vec3_CalculateDistance(&controlPoint, &startPoint);
    controlToEndDistance = Vec3_CalculateDistance(&endPoint, &controlPoint);
    doubledPolylineLength = (startToControlDistance + controlToEndDistance) * 2;
    if (doubledPolylineLength == 0) return 1;
    splineStartParameterFx12 = FX_Div(startToControlDistance, doubledPolylineLength);
    splineEndParameterFx12 = 0x1000 - FX_Div(controlToEndDistance, doubledPolylineLength);
    pathParameterFx12 = Curve_EvaluateChannel(&resource->pathParameter, transform->attachments.base.positionWhole);
    if (pathParameterFx12 <= splineStartParameterFx12) {
        if (splineStartParameterFx12 * 2 == 0) {
            position = startPoint;
        } else {
            segmentParameterFx12 = FX_Div(pathParameterFx12, splineStartParameterFx12 * 2);
            Vec3_SubtractInPlace(&controlPoint, &startPoint);
            Vec3_MultiplyFx32InPlace(&controlPoint, segmentParameterFx12);
            Vec3_AddTo(&controlPoint, &startPoint);
            position = controlPoint;
        }
    } else if (pathParameterFx12 >= splineEndParameterFx12) {
        if (0x1000 - splineStartParameterFx12 * 2 == 0) {
            position = endPoint;
        } else {
            segmentParameterFx12 = FX_Div(pathParameterFx12 - splineStartParameterFx12 * 2, 0x1000 - splineStartParameterFx12 * 2);
            Vec3_SubtractInPlace(&endPoint, &controlPoint);
            Vec3_MultiplyFx32InPlace(&endPoint, segmentParameterFx12);
            Vec3_AddTo(&endPoint, &controlPoint);
            position = endPoint;
        }
    } else {
        if (splineEndParameterFx12 - splineStartParameterFx12 == 0) {
            position = controlPoint;
        } else {
            segmentParameterFx12 = FX_Div(pathParameterFx12 - splineStartParameterFx12, splineEndParameterFx12 - splineStartParameterFx12);
            Vec3_EvaluateQuadraticBSplineFx32(segmentParameterFx12, &startPoint, &position);
        }
    }
    EfxTransform_BuildMatrices(&transform->attachments.base, &position);
    return 1;
}
