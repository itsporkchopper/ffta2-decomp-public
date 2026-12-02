#include "efx_transform_attachment.h"

void EfxTransform_EvaluateThreePointPathFirstMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut)
{
    EfxMultiPointPathResourcePrefix *resource = (EfxMultiPointPathResourcePrefix *)transform->resource;

    Curve_EvaluateAttachedMatrix(&resource->firstAttachment, transform, &transform->firstAttachment.matrix, matrixOut);
}
