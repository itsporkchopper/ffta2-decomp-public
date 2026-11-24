#include "types.h"
extern void Curve_EvaluateAttachedPosition(u8 *a, u8 *b, u8 *c, u32 d);
void EfxTransform_EvaluateFourPointPathFirstPosition(u8 *transform, u32 positionOut)
{
    Curve_EvaluateAttachedPosition(*(u8 **)(transform + 0xe0) + 0xac, transform, transform + 0xfc, positionOut);
}
