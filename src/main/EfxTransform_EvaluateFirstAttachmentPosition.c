#include "efx_transform_attachment.h"

void EfxTransform_EvaluateFirstAttachmentPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    switch (transform->resource->pathKind) {
    case 0:
        EfxTransform_EvaluateAttachedPathFirstPosition(transform, positionOut);
        break;
    case 1:
        EfxTransform_EvaluateLinearPathFirstPosition(transform, positionOut);
        break;
    case 2:
        EfxTransform_EvaluateThreePointPathFirstPosition(transform, positionOut);
        break;
    case 3:
        EfxTransform_EvaluateFourPointPathFirstPosition(transform, positionOut);
        break;
    }
}
