#include "efx_transform_attachment.h"

s32 EfxTransform_EvaluateLinearPathSecondMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut)
{
    EfxLinearPathResourcePrefix *resource = (EfxLinearPathResourcePrefix *)transform->resource;

    return Curve_EvaluateAttachedMatrix(&resource->secondAttachment, transform, &((EfxTwoAttachmentTransformState *)transform)->secondAttachment.matrix, matrixOut);
}
