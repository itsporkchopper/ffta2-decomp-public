#include "efx_transform_attachment.h"

void EfxTransform_EvaluateSecondAttachmentMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut)
{
    switch (transform->resource->pathKind) {
    case 0:
        EfxTransform_EvaluateAttachedPathSecondMatrix(transform, matrixOut);
        break;
    case 1:
        EfxTransform_EvaluateLinearPathSecondMatrix(transform, matrixOut);
        break;
    case 2:
        EfxTransform_EvaluateThreePointPathSecondMatrix(transform, matrixOut);
        break;
    case 3:
        EfxTransform_EvaluateFourPointPathSecondMatrix(transform, matrixOut);
        break;
    }
}
