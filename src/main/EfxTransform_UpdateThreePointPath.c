#include "types.h"

typedef struct { s32 v[4]; } V;
typedef struct { u8 pad0[0xe0]; u8 *resource; u8 pad1[0xc]; s32 positionWhole; u8 pad2[0xa0]; s32 r194; } S;
typedef struct { u8 pad[0x1e5]; u8 b0 : 1; u8 b1 : 1; } M;

extern s32 EfxTransform_UpdateCurves(void *self);
extern s32 Curve_EvaluateAttachedPosition(void *a, void *b, void *c, void *d);
extern s32 Curve_EvaluateChannel(void *p, s32 a);
extern void Vec3_SubtractInPlace(void *a, void *b);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 b);
extern void Vec3_AddTo(void *a, void *b);
extern void Vec3_EvaluateQuadraticBSplineFx32(s32 k, void *a, void *d);
extern s32 Vec3_CalculateDistance(void *a, void *b);
extern void EfxTransform_EvaluatePathControlPointWithAngle(void *p, s32 f, void *a, void *b, void *c, s32 x);
extern void EfxTransform_EvaluatePathControlPoint(void *p, s32 f, void *a, void *b, void *c);
extern s32 FX_Div(s32 a, s32 b);
extern void EfxTransform_BuildMatrices(void *self, void *v);

s32 EfxTransform_UpdateThreePointPath(S *transform, s32 delta)
{
    u8 *resource = transform->resource;
    s32 n6, n7, tot, x6, x7, t, k;
    V endPoint;
    V controlPoint;
    V startPoint;
    V position;
    if (EfxTransform_UpdateCurves(transform) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(resource + 0xac, transform, (u8 *)transform + 0xfc, &startPoint) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(resource + 0x130, transform, (u8 *)transform + 0x148, &endPoint) == 0) return 0;
    if (((M *)resource)->b1) {
        EfxTransform_EvaluatePathControlPointWithAngle(resource + 0x1b4, transform->positionWhole, &startPoint, &endPoint, &controlPoint, transform->r194);
    } else {
        EfxTransform_EvaluatePathControlPoint(resource + 0x1b4, transform->positionWhole, &startPoint, &endPoint, &controlPoint);
    }
    n6 = Vec3_CalculateDistance(&controlPoint, &startPoint);
    n7 = Vec3_CalculateDistance(&endPoint, &controlPoint);
    tot = (n6 + n7) * 2;
    if (tot == 0) return 1;
    x6 = FX_Div(n6, tot);
    x7 = 0x1000 - FX_Div(n7, tot);
    t = Curve_EvaluateChannel(resource + 0x234, transform->positionWhole);
    if (t <= x6) {
        if (x6 * 2 == 0) {
            position = startPoint;
        } else {
            k = FX_Div(t, x6 * 2);
            Vec3_SubtractInPlace(&controlPoint, &startPoint);
            Vec3_MultiplyFx32InPlace(&controlPoint, k);
            Vec3_AddTo(&controlPoint, &startPoint);
            position = controlPoint;
        }
    } else if (t >= x7) {
        if (0x1000 - x6 * 2 == 0) {
            position = endPoint;
        } else {
            k = FX_Div(t - x6 * 2, 0x1000 - x6 * 2);
            Vec3_SubtractInPlace(&endPoint, &controlPoint);
            Vec3_MultiplyFx32InPlace(&endPoint, k);
            Vec3_AddTo(&endPoint, &controlPoint);
            position = endPoint;
        }
    } else {
        if (x7 - x6 == 0) {
            position = controlPoint;
        } else {
            k = FX_Div(t - x6, x7 - x6);
            Vec3_EvaluateQuadraticBSplineFx32(k, &startPoint, &position);
        }
    }
    EfxTransform_BuildMatrices(transform, &position);
    return 1;
}
