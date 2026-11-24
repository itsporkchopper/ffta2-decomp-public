#include "types.h"

extern s32 Curve_EvaluateAttachedMatrix(void *a, void *b, void *c, s32 d);

typedef struct { u8 pad[0xe0]; u8 *resource; } S;

s32 EfxTransform_EvaluateLinearPathSecondMatrix(S *transform, s32 matrixOut)
{
    return Curve_EvaluateAttachedMatrix(transform->resource + 0x140, transform, (u8 *)transform + 0x148, matrixOut);
}
