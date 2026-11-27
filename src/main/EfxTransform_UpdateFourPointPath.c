#include "types.h"
typedef struct { s32 x, y, z, d; } EfxFourPointPathVectorCarrier;
typedef struct { u8 pad[0x1e5]; u8 f1e5_0 : 1; u8 useInitialFirstControlPointAngle : 1; u8 pad2[0x7f]; u8 f265_0 : 1; u8 useInitialSecondControlPointAngle : 1; } EfxFourPointPathControlFlagsView;
typedef struct { u8 pad[0xe0]; u8 *resource; u8 pad2[0xc]; s32 positionWhole; u8 pad3[0xa0]; s32 initialFirstControlPointAngle; s32 initialSecondControlPointAngle; } EfxFourPointPathTransformAccessView;
extern s32 EfxTransform_UpdateCurves(EfxFourPointPathTransformAccessView *transform);
extern s32 Curve_EvaluateAttachedPosition(u8 *attachmentDescriptor, EfxFourPointPathTransformAccessView *transform, u8 *cachedAttachmentMatrix, EfxFourPointPathVectorCarrier *positionOut);
extern void EfxTransform_EvaluatePathControlPointWithAngle(u8 *controlPointCurves, s32 evaluationIndex, EfxFourPointPathVectorCarrier *startPoint, EfxFourPointPathVectorCarrier *endPoint, EfxFourPointPathVectorCarrier *controlPointOut, s32 angleOverride);
extern void EfxTransform_EvaluatePathControlPoint(u8 *controlPointCurves, s32 evaluationIndex, EfxFourPointPathVectorCarrier *startPoint, EfxFourPointPathVectorCarrier *endPoint, EfxFourPointPathVectorCarrier *controlPointOut);
extern s32 Vec3_CalculateDistance(EfxFourPointPathVectorCarrier *firstPoint, EfxFourPointPathVectorCarrier *secondPoint);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern s32 Curve_EvaluateChannel(u8 *channel, s32 evaluationIndex);
extern void Vec3_SubtractInPlace(EfxFourPointPathVectorCarrier *destination, EfxFourPointPathVectorCarrier *subtrahend);
extern void Vec3_MultiplyFx32InPlace(EfxFourPointPathVectorCarrier *vector, s32 factorFx12);
extern void Vec3_AddTo(EfxFourPointPathVectorCarrier *destination, EfxFourPointPathVectorCarrier *addend);
extern void Vec3_EvaluateQuadraticBSplineFx32(s32 parameterFx12, EfxFourPointPathVectorCarrier *controlPoints, EfxFourPointPathVectorCarrier *positionOut);
extern void EfxTransform_BuildMatrices(EfxFourPointPathTransformAccessView *transform, EfxFourPointPathVectorCarrier *pathPosition);

#pragma opt_lifetimes off
s32 EfxTransform_UpdateFourPointPath(EfxFourPointPathTransformAccessView *transform, u32 deltaFx12)
{
    EfxFourPointPathVectorCarrier endPoint, secondControlPoint, firstControlPoint, startPoint, position;
    s32 l2;
    s32 a;
    s32 doubledPolylineLength;
    u8 *resource;
    s32 splineJoinParameterFx12;
    s32 l3;
    s32 pathParameterFx12;
    resource = transform->resource;

    if (EfxTransform_UpdateCurves(transform) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(resource + 0xac, transform, (u8 *)transform + 0xfc, &startPoint) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(resource + 0x130, transform, (u8 *)transform + 0x148, &endPoint) == 0) return 0;
    if (((EfxFourPointPathControlFlagsView *)resource)->useInitialFirstControlPointAngle) {
        EfxTransform_EvaluatePathControlPointWithAngle(resource + 0x1b4, transform->positionWhole, &startPoint, &endPoint, &firstControlPoint, transform->initialFirstControlPointAngle);
    } else {
        EfxTransform_EvaluatePathControlPoint(resource + 0x1b4, transform->positionWhole, &startPoint, &endPoint, &firstControlPoint);
    }
    if (((EfxFourPointPathControlFlagsView *)resource)->useInitialSecondControlPointAngle) {
        EfxTransform_EvaluatePathControlPointWithAngle(resource + 0x234, transform->positionWhole, &startPoint, &endPoint, &secondControlPoint, transform->initialSecondControlPointAngle);
    } else {
        EfxTransform_EvaluatePathControlPoint(resource + 0x234, transform->positionWhole, &startPoint, &endPoint, &secondControlPoint);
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
    pathParameterFx12 = Curve_EvaluateChannel(resource + 0x2b4, transform->positionWhole);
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
    EfxTransform_BuildMatrices(transform, &position);
    return 1;
}
