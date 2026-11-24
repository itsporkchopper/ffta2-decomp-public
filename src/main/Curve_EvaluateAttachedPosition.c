#include "types.h"
extern void Curve_EvaluateAttachedPositionCore(u8 *a, u8 *b, u8 *c, u32 d);
void Curve_EvaluateAttachedPosition(u8 *a, u8 *b, u8 *c, u32 d)
{
    Curve_EvaluateAttachedPositionCore(a, b, c, d);
}
