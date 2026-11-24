#include "types.h"

extern s32 EfxTransform_UpdateCurves(void *self);
extern s32 Curve_EvaluateAttachedPosition(void *a, void *b, void *c, void *d);
extern void EfxTransform_BuildMatrices(void *self, void *v);

typedef struct { u8 pad[0xe0]; u8 *resource; } S;

s32 EfxTransform_UpdateAttachedPath(S *transform, s32 delta)
{
    u32 position[4];
    u8 *resource = transform->resource;
    if (EfxTransform_UpdateCurves(transform) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(resource + 0xac, transform, (u8 *)transform + 0xfc, position) == 0) return 0;
    EfxTransform_BuildMatrices(transform, position);
    return 1;
}
