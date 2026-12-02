#include "efx_transform_attachment.h"

extern const s16 gFxSinCosTable[];
extern void Vec3_SubtractInPlace(void *a, void *b);
extern void Mtx_BuildBasisFromXDirection(void *out, void *b, void *c);
extern s32 Curve_EvaluateChannel(EfxCurve *channel, s32 evaluationIndex);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 k);
extern void Vec3_AddTo(void *a, void *b);
extern void Mtx_SetCurrent(void *source);
extern void Mtx_TransformPoint(void *src, void *out);

void EfxTransform_EvaluatePathControlPoint(EfxPathControlPointResource *curves, s32 curvePosition,
    EfxElementVec4 *startPoint, EfxElementVec4 *endPoint, EfxElementVec4 *positionOut)
{
    EfxElementVec4 radialPosition;
    EfxElementVec4 axisPosition;
    EfxElementMatrix basisMatrix;
    s32 axisWeight;
    s32 radius;
    s32 angle;
    u32 trigIndex;
    axisPosition = *endPoint;
    Vec3_SubtractInPlace(&axisPosition, startPoint);
    radialPosition.x = 0;
    radialPosition.z = 0;
    radialPosition.y = 0x1000;
    Mtx_BuildBasisFromXDirection(&basisMatrix, &axisPosition, &radialPosition);
    axisWeight = Curve_EvaluateChannel(&curves->positionAlongPath, curvePosition);
    Vec3_MultiplyFx32InPlace(&axisPosition, axisWeight);
    Vec3_AddTo(&axisPosition, startPoint);
    basisMatrix.rows[3] = axisPosition;
    Mtx_SetCurrent(&basisMatrix);
    radius = Curve_EvaluateChannel(&curves->radius, curvePosition);
    angle = Curve_EvaluateChannel(&curves->angle, curvePosition);
    radialPosition.x = 0;
    trigIndex = ((u16)angle >> 4) * 2;
    radialPosition.y = (radius * gFxSinCosTable[trigIndex]) >> 12;
    radialPosition.z = (radius * gFxSinCosTable[trigIndex + 1]) >> 12;
    Mtx_TransformPoint(&radialPosition, &radialPosition);
    *positionOut = radialPosition;
}
