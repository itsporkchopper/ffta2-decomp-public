#include "types.h"
extern void Curve_RelocateVectorTables(u8 *a, u32 b);
u8 *Curve_RelocateAttachedPosition(u8 *a, u32 b)
{
    Curve_RelocateVectorTables(a, b);
    return a + 0x84;
}
