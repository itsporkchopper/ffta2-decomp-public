#include "types.h"
typedef struct { float x, y, z, w; } F4;
extern const float gPointCurveStartBasis[];
extern const float gPointCurveEndBasis[];
extern const float gPointCurveInteriorBasis[];
extern void Math_TransformVec4F32(float *out, const float *m, const float *v);
void Curve_EvaluatePointF32(F4 *out, F4 *controlPoints, s32 pointCount, float parameter) {
    F4 pointMatrix[4];
    float weights[4];
    float parameterPowers[4];
    s32 segment;
    const float *basis;
    if (pointCount <= 2) {
        ((float *)out)[0] = ((float *)controlPoints)[0] + parameter * (((float *)controlPoints)[4] - ((float *)controlPoints)[0]);
        ((float *)out)[1] = ((float *)controlPoints)[1] + parameter * (((float *)controlPoints)[5] - ((float *)controlPoints)[1]);
        ((float *)out)[2] = ((float *)controlPoints)[2] + parameter * (((float *)controlPoints)[6] - ((float *)controlPoints)[2]);
        return;
    }
    segment = (s32)parameter;
    parameter = parameter - (float)segment;
    parameterPowers[3] = 1.0f;
    parameterPowers[2] = parameter;
    parameterPowers[1] = parameter * parameter;
    parameterPowers[0] = parameter * parameterPowers[1];
    if (segment >= pointCount - 1) {
        *out = (controlPoints + pointCount)[-1];
        return;
    }
    if (segment < 1) {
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
        basis = gPointCurveStartBasis;
    } else if (segment >= pointCount - 2) {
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
        basis = gPointCurveEndBasis;
    } else {
        pointMatrix[0].x = controlPoints[segment - 1].x;
        pointMatrix[0].y = controlPoints[segment - 1].y;
        pointMatrix[0].z = controlPoints[segment - 1].z;
        pointMatrix[0].w = controlPoints[segment - 1].w;
        pointMatrix[1].x = controlPoints[segment].x;
        pointMatrix[1].y = controlPoints[segment].y;
        pointMatrix[1].z = controlPoints[segment].z;
        pointMatrix[1].w = controlPoints[segment].w;
        pointMatrix[2].x = controlPoints[segment + 1].x;
        pointMatrix[2].y = controlPoints[segment + 1].y;
        pointMatrix[2].z = controlPoints[segment + 1].z;
        pointMatrix[2].w = controlPoints[segment + 1].w;
        pointMatrix[3].x = controlPoints[segment + 2].x;
        pointMatrix[3].y = controlPoints[segment + 2].y;
        pointMatrix[3].z = controlPoints[segment + 2].z;
        pointMatrix[3].w = controlPoints[segment + 2].w;
        basis = gPointCurveInteriorBasis;
    }
    Math_TransformVec4F32(weights, basis, parameterPowers);
    Math_TransformVec4F32((float *)out, (float *)pointMatrix, weights);
    ((float *)out)[0] *= 0.5f;
    ((float *)out)[1] *= 0.5f;
    ((float *)out)[2] *= 0.5f;
    ((float *)out)[3] *= 0.5f;
}
