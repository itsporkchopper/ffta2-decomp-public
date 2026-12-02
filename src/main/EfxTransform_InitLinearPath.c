#include "efx_transform_attachment.h"

s32 EfxTransform_InitLinearPath(EfxTwoAttachmentTransformState *transform)
{
    Curve_InitAttachedPositionState(&transform->base.firstAttachment, transform->base.key);
    Curve_InitAttachedPositionState(&transform->secondAttachment, transform->base.key);
    return EfxTransform_UpdateLinearPath(transform, 0);
}
