#include "types.h"

typedef struct { s32 v[4]; } EfxThreePointPathVectorCarrier;
typedef struct { u8 pad0[0xe0]; u8 *resource; u8 pad1[0xc]; s32 positionWhole; u8 pad2[0xa0]; s32 initialControlPointAngle; } EfxThreePointPathTransformAccessView;
typedef struct { u8 pad[0x1e5]; u8 b0 : 1; u8 useInitialControlPointAngle : 1; } EfxThreePointPathControlFlagsView;

extern s32 EfxTransform_UpdateCurves(void *transform);
extern s32 Curve_EvaluateAttachedPosition(void *attachmentDescriptor, void *transform, void *cachedAttachmentMatrix, void *positionOut);
extern s32 Curve_EvaluateChannel(void *channel, s32 evaluationIndex);
extern void Vec3_SubtractInPlace(void *destination, void *subtrahend);
extern void Vec3_MultiplyFx32InPlace(void *vector, s32 factorFx12);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Vec3_EvaluateQuadraticBSplineFx32(s32 parameterFx12, void *controlPoints, void *positionOut);
extern s32 Vec3_CalculateDistance(void *firstPoint, void *secondPoint);
extern void EfxTransform_EvaluatePathControlPointWithAngle(void *controlPointCurves, s32 evaluationIndex, void *startPoint, void *endPoint, void *controlPointOut, s32 angleOverride);
extern void EfxTransform_EvaluatePathControlPoint(void *controlPointCurves, s32 evaluationIndex, void *startPoint, void *endPoint, void *controlPointOut);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void EfxTransform_BuildMatrices(void *transform, void *pathPosition);

s32 EfxTransform_UpdateThreePointPath(EfxThreePointPathTransformAccessView *transform, s32 deltaFx12)
{
    u8 *resource = transform->resource;
    s32 startToControlDistance, controlToEndDistance, doubledPolylineLength, splineStartParameterFx12, splineEndParameterFx12, pathParameterFx12, segmentParameterFx12;
    EfxThreePointPathVectorCarrier endPoint;
    EfxThreePointPathVectorCarrier controlPoint;
    EfxThreePointPathVectorCarrier startPoint;
    EfxThreePointPathVectorCarrier position;
    if (EfxTransform_UpdateCurves(transform) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(resource + 0xac, transform, (u8 *)transform + 0xfc, &startPoint) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(resource + 0x130, transform, (u8 *)transform + 0x148, &endPoint) == 0) return 0;
    if (((EfxThreePointPathControlFlagsView *)resource)->useInitialControlPointAngle) {
        EfxTransform_EvaluatePathControlPointWithAngle(resource + 0x1b4, transform->positionWhole, &startPoint, &endPoint, &controlPoint, transform->initialControlPointAngle);
    } else {
        EfxTransform_EvaluatePathControlPoint(resource + 0x1b4, transform->positionWhole, &startPoint, &endPoint, &controlPoint);
    }
    startToControlDistance = Vec3_CalculateDistance(&controlPoint, &startPoint);
    controlToEndDistance = Vec3_CalculateDistance(&endPoint, &controlPoint);
    doubledPolylineLength = (startToControlDistance + controlToEndDistance) * 2;
    if (doubledPolylineLength == 0) return 1;
    splineStartParameterFx12 = FX_Div(startToControlDistance, doubledPolylineLength);
    splineEndParameterFx12 = 0x1000 - FX_Div(controlToEndDistance, doubledPolylineLength);
    pathParameterFx12 = Curve_EvaluateChannel(resource + 0x234, transform->positionWhole);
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
    EfxTransform_BuildMatrices(transform, &position);
    return 1;
}
