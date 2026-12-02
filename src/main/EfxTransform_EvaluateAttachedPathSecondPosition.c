#include "efx_transform_attachment.h"

s32 EfxTransform_EvaluateAttachedPathSecondPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    EfxAttachedPathResource *resource = (EfxAttachedPathResource *)transform->resource;

    return Curve_EvaluateAttachedPosition(&resource->attachment, transform, &transform->firstAttachment, positionOut);
}
