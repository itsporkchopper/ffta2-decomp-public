#include "types.h"

extern void Curve_RelocateVectorTables(void *p, u32 b);

u8 *EfxTransformResource_RelocateVectorCurves(u8 *transformCurves, u32 relocationBase)
{
    Curve_RelocateVectorTables(transformCurves, relocationBase);
    Curve_RelocateVectorTables(transformCurves + 0x34, relocationBase);
    Curve_RelocateVectorTables(transformCurves + 0x68, relocationBase);
    return transformCurves + 0xac;
}
