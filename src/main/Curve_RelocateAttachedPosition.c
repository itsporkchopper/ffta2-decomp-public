#include "efx_transform_attachment.h"

extern EfxCurveVector *Curve_RelocateVectorTables(EfxCurveVector *curve, s32 relocationDelta);

u8 *Curve_RelocateAttachedPosition(CurveAttachmentDescriptor *descriptor, s32 relocationDelta)
{
    Curve_RelocateVectorTables(&descriptor->offset, relocationDelta);
    return (u8 *)(descriptor + 1);
}
