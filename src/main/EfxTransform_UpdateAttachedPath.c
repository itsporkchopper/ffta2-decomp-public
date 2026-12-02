#include "efx_transform_attachment.h"



s32 EfxTransform_UpdateAttachedPath(EfxTransformAttachmentState *transform, s32 delta)
{
    EfxElementVec4 position[1]; /* Keep the native stack protector for this scratch buffer. */
    EfxAttachedPathResource *resource = (EfxAttachedPathResource *)transform->resource;
    if (EfxTransform_UpdateCurves(transform, delta) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(&resource->attachment, transform, &transform->firstAttachment, position) == 0) return 0;
    EfxTransform_BuildMatrices(transform, position);
    return 1;
}
