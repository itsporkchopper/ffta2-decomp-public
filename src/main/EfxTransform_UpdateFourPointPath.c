#include "efx_transform_attachment.h"
extern s32 Vec3_CalculateDistance(EfxElementVec4 *firstPoint, EfxElementVec4 *secondPoint);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern s32 Curve_EvaluateChannel(EfxCurve *channel, s32 evaluationIndex);
extern void Vec3_SubtractInPlace(EfxElementVec4 *destination, EfxElementVec4 *subtrahend);
extern void Vec3_MultiplyFx32InPlace(EfxElementVec4 *vector, s32 factorFx12);
extern void Vec3_AddTo(EfxElementVec4 *destination, EfxElementVec4 *addend);
extern void Vec3_EvaluateQuadraticBSplineFx32(s32 parameterFx12, EfxElementVec4 *controlPoints, EfxElementVec4 *positionOut);

#pragma opt_lifetimes off
s32 EfxTransform_UpdateFourPointPath(EfxFourPointPathTransformState *transform, u32 deltaFx12)
{
    EfxElementVec4 endPoint, secondControlPoint, firstControlPoint, startPoint, position;
    s32 l2;
    s32 a;
    s32 doubledPolylineLength;
    EfxFourPointPathResourcePrefix *resource;
    s32 splineJoinParameterFx12;
    s32 l3;
    s32 pathParameterFx12;
    resource = (EfxFourPointPathResourcePrefix *)transform->attachments.base.resource;

    if (EfxTransform_UpdateCurves(&transform->attachments.base, deltaFx12) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(&resource->attachments.firstAttachment, &transform->attachments.base,
            &transform->attachments.base.firstAttachment, &startPoint) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(&resource->attachments.secondAttachment, &transform->attachments.base,
            &transform->attachments.secondAttachment, &endPoint) == 0) return 0;
    if (resource->firstControlPoint.useInitialAngle) {
        EfxTransform_EvaluatePathControlPointWithAngle(&resource->firstControlPoint, transform->attachments.base.positionWhole, &startPoint, &endPoint, &firstControlPoint, transform->initialFirstControlPointAngle);
    } else {
        EfxTransform_EvaluatePathControlPoint(&resource->firstControlPoint, transform->attachments.base.positionWhole, &startPoint, &endPoint, &firstControlPoint);
    }
    if (resource->secondControlPoint.useInitialAngle) {
        EfxTransform_EvaluatePathControlPointWithAngle(&resource->secondControlPoint, transform->attachments.base.positionWhole, &startPoint, &endPoint, &secondControlPoint, transform->initialSecondControlPointAngle);
    } else {
        EfxTransform_EvaluatePathControlPoint(&resource->secondControlPoint, transform->attachments.base.positionWhole, &startPoint, &endPoint, &secondControlPoint);
    }
    a = Vec3_CalculateDistance(&firstControlPoint, &startPoint);
    l2 = Vec3_CalculateDistance(&secondControlPoint, &firstControlPoint);
    l3 = Vec3_CalculateDistance(&endPoint, &secondControlPoint);
    doubledPolylineLength = (a + l2 + l3) << 1;
    if (doubledPolylineLength == 0) return 1;
    a = FX_Div(a, doubledPolylineLength);
    splineJoinParameterFx12 = FX_Div(l2, doubledPolylineLength) + (a << 1);
    l2 = a << 1;
    l3 = 0x1000 - FX_Div(l3, doubledPolylineLength);
    pathParameterFx12 = Curve_EvaluateChannel(&resource->pathParameter, transform->attachments.base.positionWhole);
    if (pathParameterFx12 < a) {
        if (l2 == 0) {
            position = startPoint;
        } else {
            l3 = FX_Div(pathParameterFx12, l2);
            Vec3_SubtractInPlace(&firstControlPoint, &startPoint);
            Vec3_MultiplyFx32InPlace(&firstControlPoint, l3);
            Vec3_AddTo(&firstControlPoint, &startPoint);
            position = firstControlPoint;
        }
    } else if (pathParameterFx12 >= l3) {
        s32 trailingLineParameterSpanFx12 = (0x1000 - l3) << 1;
        if (trailingLineParameterSpanFx12 == 0) {
            position = endPoint;
        } else {
            l3 = FX_Div(pathParameterFx12 - (0x1000 - trailingLineParameterSpanFx12), trailingLineParameterSpanFx12);
            Vec3_SubtractInPlace(&endPoint, &secondControlPoint);
            Vec3_MultiplyFx32InPlace(&endPoint, l3);
            Vec3_AddTo(&endPoint, &secondControlPoint);
            position = endPoint;
        }
    } else if (pathParameterFx12 < splineJoinParameterFx12) {
        s32 firstSplineParameterSpanFx12 = splineJoinParameterFx12 - a;
        if (firstSplineParameterSpanFx12 == 0) {
            position = firstControlPoint;
        } else {
            Vec3_EvaluateQuadraticBSplineFx32(FX_Div(pathParameterFx12 - a, firstSplineParameterSpanFx12), &startPoint, &position);
        }
    } else {
        s32 secondSplineParameterSpanFx12 = l3 - splineJoinParameterFx12;
        if (secondSplineParameterSpanFx12 == 0) {
            position = secondControlPoint;
        } else {
            Vec3_EvaluateQuadraticBSplineFx32(FX_Div(pathParameterFx12 - splineJoinParameterFx12, secondSplineParameterSpanFx12), &firstControlPoint, &position);
        }
    }
    EfxTransform_BuildMatrices(&transform->attachments.base, &position);
    return 1;
}
