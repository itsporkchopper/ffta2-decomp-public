#include "efx_transform_attachment.h"

s32 EfxTransform_InitAttachedPath(EfxTransformAttachmentState *transform)
{
    Curve_InitAttachedPositionState(&transform->firstAttachment, transform->key);
    return EfxTransform_UpdateAttachedPath(transform, 0);
}
