#include "types.h"

extern void EfxTransformResource_RelocateVectorCurves(void *self, s32 a);
extern void Curve_RelocateAttachedPosition(void *p, s32 a);

void *EfxTransformResource_RelocateAttachedPath(u8 *resource, s32 relocationBase)
{
    EfxTransformResource_RelocateVectorCurves(resource, relocationBase);
    Curve_RelocateAttachedPosition(resource + 0xac, relocationBase);
    return resource + 0x130;
}
