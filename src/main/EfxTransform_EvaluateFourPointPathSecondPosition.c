#include "types.h"
extern void Curve_EvaluateAttachedPosition(u8 *a, u8 *b, u8 *c, u32 d);
void EfxTransform_EvaluateFourPointPathSecondPosition(u8 *transform, u32 positionOut)
{
    Curve_EvaluateAttachedPosition(*(u8 **)(transform + 0xe0) + 0x130, transform, transform + 0x148, positionOut);
}
