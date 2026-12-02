#include "efx_transform_attachment.h"

extern EfxCurve *Curve_RelocateChannelTables(EfxCurve *curve, s32 relocationDelta);

u8 *EfxTransformResource_RelocateLinearPath(EfxLinearPathResourcePrefix *resource, s32 relocationDelta)
{
    EfxTransformResource_RelocateVectorCurves(&resource->base, relocationDelta);
    Curve_RelocateChannelTables(&resource->weight, relocationDelta);
    Curve_RelocateAttachedPosition(&resource->firstAttachment, relocationDelta);
    Curve_RelocateAttachedPosition(&resource->secondAttachment, relocationDelta);
    return (u8 *)(resource + 1);
}
