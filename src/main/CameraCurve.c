#include "types.h"
typedef struct { float x, y, z, w; } CurvePointF32;

typedef struct {
    CurvePointF32 controlPoints[4];
    float parameter;
    float parameterLimit;
    float parameterStep;
} CameraCurve;

const float gPointCurveInteriorBasis[16] = {
    -1.0f, 3.0f, -3.0f, 1.0f,
    2.0f, -5.0f, 4.0f, -1.0f,
    -1.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 2.0f, 0.0f, 0.0f,
};

const float gPointCurveStartBasis[16] = {
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, -2.0f, 1.0f,
    0.0f, -3.0f, 4.0f, -1.0f,
    0.0f, 2.0f, 0.0f, 0.0f,
};

const float gPointCurveEndBasis[16] = {
    0.0f, 0.0f, 0.0f, 0.0f,
    1.0f, -2.0f, 1.0f, 0.0f,
    -1.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 2.0f, 0.0f, 0.0f,
};

extern void Math_TransformVec4F32(float *out, const float *matrix, const float *vector);
extern void Map_GetViewPosition(s16 *x, s16 *y);
extern void Map_SetViewPosition(s32 x, s32 y);
extern s32 abs(s32 x);
extern double ceil(double x);

void Curve_EvaluatePointF32(CurvePointF32 *out, CurvePointF32 *controlPoints, s32 pointCount, float parameter) {
    CurvePointF32 pointMatrix[4];
    float weights[4];
    float parameterPowers[4];
    s32 segmentIndex;
    const float *segmentBasis;
    if (pointCount <= 2) {
        ((float *)out)[0] = ((float *)controlPoints)[0] + parameter * (((float *)controlPoints)[4] - ((float *)controlPoints)[0]);
        ((float *)out)[1] = ((float *)controlPoints)[1] + parameter * (((float *)controlPoints)[5] - ((float *)controlPoints)[1]);
        ((float *)out)[2] = ((float *)controlPoints)[2] + parameter * (((float *)controlPoints)[6] - ((float *)controlPoints)[2]);
        return;
    }
    segmentIndex = (s32)parameter;
    parameter = parameter - (float)segmentIndex;
    parameterPowers[3] = 1.0f;
    parameterPowers[2] = parameter;
    parameterPowers[1] = parameter * parameter;
    parameterPowers[0] = parameter * parameterPowers[1];
    if (segmentIndex >= pointCount - 1) {
        *out = (controlPoints + pointCount)[-1];
        return;
    }
    if (segmentIndex < 1) {
        pointMatrix[0].x = 0.0f;
        pointMatrix[0].y = 0.0f;
        pointMatrix[0].z = 0.0f;
        pointMatrix[0].w = 0.0f;
        pointMatrix[1].x = controlPoints[0].x;
        pointMatrix[1].y = controlPoints[0].y;
        pointMatrix[1].z = controlPoints[0].z;
        pointMatrix[1].w = controlPoints[0].w;
        pointMatrix[2].x = controlPoints[1].x;
        pointMatrix[2].y = controlPoints[1].y;
        pointMatrix[2].z = controlPoints[1].z;
        pointMatrix[2].w = controlPoints[1].w;
        pointMatrix[3].x = controlPoints[2].x;
        pointMatrix[3].y = controlPoints[2].y;
        pointMatrix[3].z = controlPoints[2].z;
        pointMatrix[3].w = controlPoints[2].w;
        segmentBasis = gPointCurveStartBasis;
    } else if (segmentIndex >= pointCount - 2) {
        pointMatrix[0].x = controlPoints[pointCount - 3].x;
        pointMatrix[0].y = controlPoints[pointCount - 3].y;
        pointMatrix[0].z = controlPoints[pointCount - 3].z;
        pointMatrix[0].w = controlPoints[pointCount - 3].w;
        pointMatrix[1].x = controlPoints[pointCount - 2].x;
        pointMatrix[1].y = controlPoints[pointCount - 2].y;
        pointMatrix[1].z = controlPoints[pointCount - 2].z;
        pointMatrix[1].w = controlPoints[pointCount - 2].w;
        pointMatrix[2].x = controlPoints[pointCount - 1].x;
        pointMatrix[2].y = controlPoints[pointCount - 1].y;
        pointMatrix[2].z = controlPoints[pointCount - 1].z;
        pointMatrix[2].w = controlPoints[pointCount - 1].w;
        pointMatrix[3].x = 0.0f;
        pointMatrix[3].y = 0.0f;
        pointMatrix[3].z = 0.0f;
        pointMatrix[3].w = 0.0f;
        segmentBasis = gPointCurveEndBasis;
    } else {
        pointMatrix[0].x = controlPoints[segmentIndex - 1].x;
        pointMatrix[0].y = controlPoints[segmentIndex - 1].y;
        pointMatrix[0].z = controlPoints[segmentIndex - 1].z;
        pointMatrix[0].w = controlPoints[segmentIndex - 1].w;
        pointMatrix[1].x = controlPoints[segmentIndex].x;
        pointMatrix[1].y = controlPoints[segmentIndex].y;
        pointMatrix[1].z = controlPoints[segmentIndex].z;
        pointMatrix[1].w = controlPoints[segmentIndex].w;
        pointMatrix[2].x = controlPoints[segmentIndex + 1].x;
        pointMatrix[2].y = controlPoints[segmentIndex + 1].y;
        pointMatrix[2].z = controlPoints[segmentIndex + 1].z;
        pointMatrix[2].w = controlPoints[segmentIndex + 1].w;
        pointMatrix[3].x = controlPoints[segmentIndex + 2].x;
        pointMatrix[3].y = controlPoints[segmentIndex + 2].y;
        pointMatrix[3].z = controlPoints[segmentIndex + 2].z;
        pointMatrix[3].w = controlPoints[segmentIndex + 2].w;
        segmentBasis = gPointCurveInteriorBasis;
    }
    Math_TransformVec4F32(weights, segmentBasis, parameterPowers);
    Math_TransformVec4F32((float *)out, (float *)pointMatrix, weights);
    ((float *)out)[0] *= 0.5f;
    ((float *)out)[1] *= 0.5f;
    ((float *)out)[2] *= 0.5f;
    ((float *)out)[3] *= 0.5f;
}

void CameraCurve_InitThreePointMove(CameraCurve *curve, s32 destinationViewX, s32 destinationViewY, s32 stepCount) {
    s16 viewX, viewY;
    s32 startViewX, startViewY;
    Map_GetViewPosition(&viewX, &viewY);
    startViewX = viewX;
    curve->controlPoints[0].x = (float)startViewX;
    startViewY = viewY;
    curve->controlPoints[0].y = (float)startViewY;
    curve->controlPoints[0].z = 0.0f;
    curve->controlPoints[0].x *= 0.1f;
    curve->controlPoints[0].y *= 0.1f;
    if (startViewX == destinationViewX && destinationViewY == startViewY) {
        curve->controlPoints[1] = curve->controlPoints[0];
        curve->parameterLimit = 1.0f;
        curve->parameter = 1.0f;
        return;
    }
    curve->controlPoints[2].x = (float)destinationViewX;
    curve->controlPoints[2].y = (float)destinationViewY;
    curve->controlPoints[2].z = 0.0f;
    curve->controlPoints[2].x *= 0.1f;
    curve->controlPoints[2].y *= 0.1f;
    curve->controlPoints[1].x = curve->controlPoints[0].x + 0.8f * (curve->controlPoints[2].x - curve->controlPoints[0].x);
    curve->controlPoints[1].y = curve->controlPoints[0].y + 0.8f * (curve->controlPoints[2].y - curve->controlPoints[0].y);
    curve->controlPoints[1].z = 0.0f;
    curve->parameter = 0.0f;
    curve->parameterStep = 3.0f / (float)stepCount;
    curve->parameterStep = curve->parameterStep + (3.0f - curve->parameterStep * (float)stepCount) / 3.0f;
    curve->parameterLimit = 3.0f;
}

void CameraCurve_InitFourPointMove(CameraCurve *curve, s32 destinationViewX, s32 destinationViewY, s32 stepCount) {
    s16 viewX, viewY;
    s32 startViewY, startViewX;
    s32 distanceY, distanceX, maxAxisDistance;
    Map_GetViewPosition(&viewX, &viewY);
    startViewX = viewX;
    curve->controlPoints[0].x = (float)startViewX;
    startViewY = viewY;
    curve->controlPoints[0].y = (float)startViewY;
    curve->controlPoints[0].z = 0.0f;
    curve->controlPoints[0].x *= 0.1f;
    curve->controlPoints[0].y *= 0.1f;
    if (startViewX == destinationViewX && destinationViewY == startViewY) {
        curve->controlPoints[1] = curve->controlPoints[0];
        curve->parameterLimit = 1.0f;
        curve->parameter = 1.0f;
        return;
    }
    distanceY = abs(destinationViewY - startViewY);
    distanceX = abs(destinationViewX - startViewX);
    maxAxisDistance = distanceX;
    if (maxAxisDistance < distanceY) maxAxisDistance = distanceY;
    if (stepCount > maxAxisDistance) {
        stepCount = maxAxisDistance;
        if (maxAxisDistance == 0) stepCount = 1;
    }
    curve->controlPoints[3].x = (float)destinationViewX;
    curve->controlPoints[3].y = (float)destinationViewY;
    curve->controlPoints[3].z = 0.0f;
    curve->controlPoints[3].x *= 0.1f;
    curve->controlPoints[3].y *= 0.1f;
    curve->controlPoints[1].x = curve->controlPoints[0].x + 0.2f * (curve->controlPoints[3].x - curve->controlPoints[0].x);
    curve->controlPoints[1].y = curve->controlPoints[0].y + 0.2f * (curve->controlPoints[3].y - curve->controlPoints[0].y);
    curve->controlPoints[1].z = 0.0f;
    curve->controlPoints[2].x = curve->controlPoints[0].x + 0.8f * (curve->controlPoints[3].x - curve->controlPoints[0].x);
    curve->controlPoints[2].y = curve->controlPoints[0].y + 0.8f * (curve->controlPoints[3].y - curve->controlPoints[0].y);
    curve->controlPoints[2].z = 0.0f;
    curve->parameter = 0.0f;
    curve->parameterStep = 4.0f / (float)stepCount;
    curve->parameterStep = curve->parameterStep + (4.0f - curve->parameterStep * (float)stepCount) / 4.0f;
    curve->parameterLimit = 4.0f;
}

BOOL CameraCurve_Update(CameraCurve *curve) {
    CurvePointF32 point;
    curve->parameter = curve->parameter + curve->parameterStep;
    Curve_EvaluatePointF32(&point, curve->controlPoints, (s32)curve->parameterLimit, curve->parameter);
    point.x *= 10.0f; point.x = (float)ceil((double)point.x); point.y *= 10.0f; point.y = (float)ceil((double)point.y);
    Map_SetViewPosition((s32)point.x, (s32)point.y);
    return curve->parameter >= curve->parameterLimit;
}
