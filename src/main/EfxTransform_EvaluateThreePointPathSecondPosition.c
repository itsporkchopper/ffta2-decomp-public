#include "types.h"

extern s32 Curve_EvaluateAttachedPosition(void *a, void *b, void *c, s32 d);

typedef struct { u8 pad[0xe0]; u8 *resource; } S;

s32 EfxTransform_EvaluateThreePointPathSecondPosition(S *transform, s32 positionOut)
{
    return Curve_EvaluateAttachedPosition(transform->resource + 0x130, transform, (u8 *)transform + 0x148, positionOut);
}
