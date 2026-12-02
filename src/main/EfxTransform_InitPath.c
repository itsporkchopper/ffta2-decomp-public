#include "efx_transform_attachment.h"

u32 EfxTransform_InitPath(EfxTransformAttachmentState *transform)
{
    switch (transform->resource->pathKind) {
    case 0:
        return EfxTransform_InitAttachedPath(transform);
    case 1:
        return EfxTransform_InitLinearPath((EfxTwoAttachmentTransformState *)transform);
    case 2:
        return EfxTransform_InitThreePointPath((EfxThreePointPathTransformState *)transform);
    case 3:
        return EfxTransform_InitFourPointPath((EfxFourPointPathTransformState *)transform);
    default:
        return 0;
    }
}
