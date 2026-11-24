#include "types.h"
extern void Curve_EvaluateAttachedMatrix(u8 *a, u8 *b, u8 *c, u32 d);
void EfxTransform_EvaluateThreePointPathSecondMatrix(u8 *transform, u32 matrixOut)
{
    Curve_EvaluateAttachedMatrix(*(u8 **)(transform + 0xe0) + 0x130, transform, transform + 0x148, matrixOut);
}
