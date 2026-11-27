#include "types.h"

typedef struct { s32 v[4]; } V;
typedef struct { u8 pad0[0xe0]; u8 *resource; u8 pad1[0xc]; s32 positionWhole; } S;

extern s32 EfxTransform_UpdateCurves(void *self);
extern s32 Curve_EvaluateAttachedPosition(void *a, void *b, void *c, void *d);
extern s32 Curve_EvaluateChannel(void *p, s32 a);
extern void Vec3_SubtractInPlace(void *a, void *b);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 b);
extern void Vec3_AddTo(void *a, void *b);
extern void EfxTransform_BuildMatrices(void *self, void *v);

s32 EfxTransform_UpdateLinearPath(S *transform, s32 delta)
{
    u8 *resource = transform->resource;
    s32 weight;
    V b;
    V a;
    if (EfxTransform_UpdateCurves(transform) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(resource + 0xbc, transform, (u8 *)transform + 0xfc, &b) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(resource + 0x140, transform, (u8 *)transform + 0x148, &a) == 0) return 0;
    weight = Curve_EvaluateChannel(resource + 0xac, transform->positionWhole);
    Vec3_SubtractInPlace(&a, &b);
    Vec3_MultiplyFx32InPlace(&a, weight);
    Vec3_AddTo(&b, &a);
    EfxTransform_BuildMatrices(transform, &b);
    return 1;
}
