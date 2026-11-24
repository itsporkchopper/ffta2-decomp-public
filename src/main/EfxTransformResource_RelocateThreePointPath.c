#include "types.h"

extern void EfxTransformResource_RelocateVectorCurves(void *self, s32 a);
extern void Curve_RelocateAttachedPosition(void *p, s32 a);
extern void EfxTransformResource_RelocateControlPointCurves(void *p, s32 a);
extern void Curve_RelocateChannelTables(void *p, s32 a);

void *EfxTransformResource_RelocateThreePointPath(u8 *resource, s32 relocationBase)
{
    EfxTransformResource_RelocateVectorCurves(resource, relocationBase);
    Curve_RelocateAttachedPosition(resource + 0xac, relocationBase);
    Curve_RelocateAttachedPosition(resource + 0x130, relocationBase);
    EfxTransformResource_RelocateControlPointCurves(resource + 0x1b4, relocationBase);
    Curve_RelocateChannelTables(resource + 0x234, relocationBase);
    return resource + 0x244;
}
