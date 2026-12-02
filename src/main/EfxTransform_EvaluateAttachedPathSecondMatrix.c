#include "efx_transform_attachment.h"

s32 EfxTransform_EvaluateAttachedPathSecondMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut)
{
    EfxAttachedPathResource *resource = (EfxAttachedPathResource *)transform->resource;

    return Curve_EvaluateAttachedMatrix(&resource->attachment, transform, &transform->firstAttachment.matrix, matrixOut);
}
