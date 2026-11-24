#include "types.h"

extern void EfxTransformResource_RelocateVectorCurves(void *self, s32 a);
extern void Curve_RelocateChannelTables(void *p, s32 a);
extern void Curve_RelocateAttachedPosition(void *p, s32 a);

void *EfxTransformResource_RelocateLinearPath(u8 *resource, s32 relocationBase)
{
    EfxTransformResource_RelocateVectorCurves(resource, relocationBase);
    Curve_RelocateChannelTables(resource + 0xac, relocationBase);
    Curve_RelocateAttachedPosition(resource + 0xbc, relocationBase);
    Curve_RelocateAttachedPosition(resource + 0x140, relocationBase);
    return resource + 0x1c4;
}
