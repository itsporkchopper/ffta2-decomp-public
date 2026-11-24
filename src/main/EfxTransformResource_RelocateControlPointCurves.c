#include "types.h"

extern void Curve_RelocateChannelTables(void *p, u32 b);

u8 *EfxTransformResource_RelocateControlPointCurves(u8 *a, u32 b)
{
    Curve_RelocateChannelTables(a, b);
    Curve_RelocateChannelTables(a + 0x10, b);
    Curve_RelocateChannelTables(a + 0x20, b);
    return a + 0x80;
}
