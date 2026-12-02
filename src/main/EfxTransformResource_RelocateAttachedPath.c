#include "efx_transform_attachment.h"

u8 *EfxTransformResource_RelocateAttachedPath(EfxAttachedPathResource *resource, s32 relocationDelta)
{
    EfxTransformResource_RelocateVectorCurves(&resource->base, relocationDelta);
    Curve_RelocateAttachedPosition(&resource->attachment, relocationDelta);
    return (u8 *)(resource + 1);
}
