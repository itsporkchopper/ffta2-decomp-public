#include "efx_transform_attachment.h"

extern EfxCurve *Curve_RelocateChannelTables(EfxCurve *curve, s32 relocationDelta);

u8 *EfxTransformResource_RelocateFourPointPath(EfxFourPointPathResourcePrefix *resource, s32 relocationDelta)
{
    EfxTransformResource_RelocateVectorCurves(&resource->attachments.base, relocationDelta);
    Curve_RelocateAttachedPosition(&resource->attachments.firstAttachment, relocationDelta);
    Curve_RelocateAttachedPosition(&resource->attachments.secondAttachment, relocationDelta);
    EfxTransformResource_RelocateControlPointCurves(&resource->firstControlPoint, relocationDelta);
    EfxTransformResource_RelocateControlPointCurves(&resource->secondControlPoint, relocationDelta);
    Curve_RelocateChannelTables(&resource->pathParameter, relocationDelta);
    return (u8 *)(resource + 1);
}
