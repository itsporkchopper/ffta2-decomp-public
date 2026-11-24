#include "types.h"

extern void Curve_RelocateChannelTables(void *p, u32 b);

u8 *EfxTransformResource_RelocateControlPointCurves(u8 *controlPointCurves, u32 relocationBase)
{
    Curve_RelocateChannelTables(controlPointCurves, relocationBase);
    Curve_RelocateChannelTables(controlPointCurves + 0x10, relocationBase);
    Curve_RelocateChannelTables(controlPointCurves + 0x20, relocationBase);
    return controlPointCurves + 0x80;
}
