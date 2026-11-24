#include "types.h"

extern s32 Curve_EvaluateAttachedMatrix(void *a, void *b, void *c, s32 d);

typedef struct { u8 pad[0xe0]; u8 *resource; } S;

s32 EfxTransform_EvaluateAttachedPathSecondMatrix(S *transform, s32 matrixOut)
{
    return Curve_EvaluateAttachedMatrix(transform->resource + 0xac, transform, (u8 *)transform + 0xfc, matrixOut);
}
