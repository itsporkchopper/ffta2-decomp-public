#include "types.h"

typedef struct V { s32 x, y, z, w; } V;
typedef struct M { s32 m[16]; } M;
extern s16 gFxSinCosFirstQuadrantView[];
extern void Vec3_SubtractInPlace(void *a, void *b);
extern void Mtx_BuildBasisFromXDirection(void *a, void *b, void *c);
extern s32 Curve_EvaluateChannel(void *a, void *b);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 b);
extern void Vec3_AddTo(void *a, void *b);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(void *a, void *b);

void EfxTransform_EvaluatePathControlPoint(u8 *controlPointCurves, void *curvePosition, void *startPoint, V *endPoint, V *positionOut)
{
    V v50;
    V v40;
    M basisMatrix;
    s32 axisWeight;
    s32 radius;
    s32 angle;
    u32 trigIndex;
    v40 = *endPoint;
    Vec3_SubtractInPlace(&v40, startPoint);
    v50.x = 0;
    v50.z = 0;
    v50.y = 0x1000;
    Mtx_BuildBasisFromXDirection(&basisMatrix, &v40, &v50);
    axisWeight = Curve_EvaluateChannel(controlPointCurves, curvePosition);
    Vec3_MultiplyFx32InPlace(&v40, axisWeight);
    Vec3_AddTo(&v40, startPoint);
    *(V *)&basisMatrix.m[12] = v40;
    Mtx_SetCurrent(&basisMatrix);
    radius = Curve_EvaluateChannel(controlPointCurves + 0x10, curvePosition);
    angle = Curve_EvaluateChannel(controlPointCurves + 0x20, curvePosition);
    v50.x = 0;
    trigIndex = ((u16)angle >> 4) * 2;
    v50.y = (radius * gFxSinCosFirstQuadrantView[trigIndex]) >> 12;
    v50.z = (radius * gFxSinCosFirstQuadrantView[trigIndex + 1]) >> 12;
    Mtx_TransformPoint(&v50, &v50);
    *positionOut = v50;
}
