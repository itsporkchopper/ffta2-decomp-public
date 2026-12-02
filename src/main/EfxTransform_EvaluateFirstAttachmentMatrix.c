#include "efx_transform_attachment.h"

void EfxTransform_EvaluateFirstAttachmentMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut)
{
    switch (transform->resource->pathKind) {
    case 0:
        EfxTransform_EvaluateAttachedPathFirstMatrix(transform, matrixOut);
        break;
    case 1:
        EfxTransform_EvaluateLinearPathFirstMatrix(transform, matrixOut);
        break;
    case 2:
        EfxTransform_EvaluateThreePointPathFirstMatrix(transform, matrixOut);
        break;
    case 3:
        EfxTransform_EvaluateFourPointPathFirstMatrix(transform, matrixOut);
        break;
    }
}
