#include "types.h"
typedef struct { s32 a, b, c, d; } V;
typedef struct { u8 pad[0x1e5]; u8 f1e5_0 : 1; u8 f1e5_1 : 1; u8 pad2[0x7f]; u8 f265_0 : 1; u8 f265_1 : 1; } D;
typedef struct { u8 pad[0xe0]; u8 *resource; u8 pad2[0xc]; s32 positionWhole; u8 pad3[0xa0]; s32 f194; s32 f198; } S;
extern s32 EfxTransform_UpdateCurves(S *s);
extern s32 Curve_EvaluateAttachedPosition(u8 *a, S *s, u8 *c, V *out);
extern void EfxTransform_EvaluatePathControlPointWithAngle(u8 *a, s32 b, V *c, V *d, V *e, s32 f);
extern void EfxTransform_EvaluatePathControlPoint(u8 *a, s32 b, V *c, V *d, V *e);
extern s32 Vec3_CalculateDistance(V *a, V *b);
extern s32 FX_Div(s32 a, s32 b);
extern s32 Curve_EvaluateChannel(u8 *a, s32 b);
extern void Vec3_SubtractInPlace(V *a, V *b);
extern void Vec3_MultiplyFx32InPlace(V *a, s32 b);
extern void Vec3_AddTo(V *a, V *b);
extern void Vec3_EvaluateQuadraticBSplineFx32(s32 t, V *a, V *out);
extern void EfxTransform_BuildMatrices(S *s, V *v);

#pragma opt_lifetimes off
s32 EfxTransform_UpdateFourPointPath(S *transform, u32 delta)
{
    V endPoint, secondControlPoint, firstControlPoint, startPoint, position;
    s32 l2;
    s32 a;
    s32 t;
    u8 *resource;
    s32 e;
    s32 l3;
    s32 r;
    resource = transform->resource;

    if (EfxTransform_UpdateCurves(transform) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(resource + 0xac, transform, (u8 *)transform + 0xfc, &startPoint) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(resource + 0x130, transform, (u8 *)transform + 0x148, &endPoint) == 0) return 0;
    if (((D *)resource)->f1e5_1) {
        EfxTransform_EvaluatePathControlPointWithAngle(resource + 0x1b4, transform->positionWhole, &startPoint, &endPoint, &firstControlPoint, transform->f194);
    } else {
        EfxTransform_EvaluatePathControlPoint(resource + 0x1b4, transform->positionWhole, &startPoint, &endPoint, &firstControlPoint);
    }
    if (((D *)resource)->f265_1) {
        EfxTransform_EvaluatePathControlPointWithAngle(resource + 0x234, transform->positionWhole, &startPoint, &endPoint, &secondControlPoint, transform->f198);
    } else {
        EfxTransform_EvaluatePathControlPoint(resource + 0x234, transform->positionWhole, &startPoint, &endPoint, &secondControlPoint);
    }
    a = Vec3_CalculateDistance(&firstControlPoint, &startPoint);
    l2 = Vec3_CalculateDistance(&secondControlPoint, &firstControlPoint);
    l3 = Vec3_CalculateDistance(&endPoint, &secondControlPoint);
    t = (a + l2 + l3) << 1;
    if (t == 0) return 1;
    a = FX_Div(a, t);
    e = FX_Div(l2, t) + (a << 1);
    l2 = a << 1;
    l3 = 0x1000 - FX_Div(l3, t);
    r = Curve_EvaluateChannel(resource + 0x2b4, transform->positionWhole);
    if (r < a) {
        if (l2 == 0) {
            position = startPoint;
        } else {
            l3 = FX_Div(r, l2);
            Vec3_SubtractInPlace(&firstControlPoint, &startPoint);
            Vec3_MultiplyFx32InPlace(&firstControlPoint, l3);
            Vec3_AddTo(&firstControlPoint, &startPoint);
            position = firstControlPoint;
        }
    } else if (r >= l3) {
        s32 k = (0x1000 - l3) << 1;
        if (k == 0) {
            position = endPoint;
        } else {
            l3 = FX_Div(r - (0x1000 - k), k);
            Vec3_SubtractInPlace(&endPoint, &secondControlPoint);
            Vec3_MultiplyFx32InPlace(&endPoint, l3);
            Vec3_AddTo(&endPoint, &secondControlPoint);
            position = endPoint;
        }
    } else if (r < e) {
        s32 k = e - a;
        if (k == 0) {
            position = firstControlPoint;
        } else {
            Vec3_EvaluateQuadraticBSplineFx32(FX_Div(r - a, k), &startPoint, &position);
        }
    } else {
        s32 k = l3 - e;
        if (k == 0) {
            position = secondControlPoint;
        } else {
            Vec3_EvaluateQuadraticBSplineFx32(FX_Div(r - e, k), &firstControlPoint, &position);
        }
    }
    EfxTransform_BuildMatrices(transform, &position);
    return 1;
}
