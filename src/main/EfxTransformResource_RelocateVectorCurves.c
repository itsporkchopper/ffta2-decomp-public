#include "types.h"

extern void Curve_RelocateVectorTables(void *p, u32 b);

u8 *EfxTransformResource_RelocateVectorCurves(u8 *a, u32 b)
{
    Curve_RelocateVectorTables(a, b);
    Curve_RelocateVectorTables(a + 0x34, b);
    Curve_RelocateVectorTables(a + 0x68, b);
    return a + 0xac;
}
