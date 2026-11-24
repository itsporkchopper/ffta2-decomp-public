#include "types.h"
extern void EfxTransformResource_RelocateVectorCurves(u8 *a);
extern void Curve_RelocateAttachedPosition(u8 *a, u32 b);
extern void EfxTransformResource_RelocateControlPointCurves(u8 *a, u32 b);
extern void Curve_RelocateChannelTables(u8 *a, u32 b);
u8 *EfxTransformResource_RelocateFourPointPath(u8 *resource, u32 relocationBase)
{
    EfxTransformResource_RelocateVectorCurves(resource);
    Curve_RelocateAttachedPosition(resource + 0xac, relocationBase);
    Curve_RelocateAttachedPosition(resource + 0x130, relocationBase);
    EfxTransformResource_RelocateControlPointCurves(resource + 0x1b4, relocationBase);
    EfxTransformResource_RelocateControlPointCurves(resource + 0x234, relocationBase);
    Curve_RelocateChannelTables(resource + 0x2b4, relocationBase);
    return resource + 0x2c4;
}
