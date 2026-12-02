#include "efx_transform_attachment.h"

s32 EfxTransform_EvaluateLinearPathFirstMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut)
{
    EfxLinearPathResourcePrefix *resource = (EfxLinearPathResourcePrefix *)transform->resource;

    return Curve_EvaluateAttachedMatrix(&resource->firstAttachment, transform, &transform->firstAttachment.matrix, matrixOut);
}
