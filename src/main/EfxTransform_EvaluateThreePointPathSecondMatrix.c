#include "efx_transform_attachment.h"

void EfxTransform_EvaluateThreePointPathSecondMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut)
{
    EfxMultiPointPathResourcePrefix *resource = (EfxMultiPointPathResourcePrefix *)transform->resource;

    Curve_EvaluateAttachedMatrix(&resource->secondAttachment, transform, &((EfxTwoAttachmentTransformState *)transform)->secondAttachment.matrix, matrixOut);
}
