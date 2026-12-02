#include "efx_transform_attachment.h"

u32 EfxTransform_Update(EfxTransformAttachmentState *transform, s32 deltaFx12)
{
    switch (transform->resource->pathKind) {
    case 0:
        return EfxTransform_UpdateAttachedPath(transform, deltaFx12);
    case 1:
        return EfxTransform_UpdateLinearPath((EfxTwoAttachmentTransformState *)transform, deltaFx12);
    case 2:
        return EfxTransform_UpdateThreePointPath((EfxThreePointPathTransformState *)transform, deltaFx12);
    case 3:
        return EfxTransform_UpdateFourPointPath((EfxFourPointPathTransformState *)transform, (u32)deltaFx12);
    default:
        return 0;
    }
}
