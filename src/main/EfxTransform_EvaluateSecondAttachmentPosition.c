#include "efx_transform_attachment.h"

void EfxTransform_EvaluateSecondAttachmentPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    switch (transform->resource->pathKind) {
    case 0:
        EfxTransform_EvaluateAttachedPathSecondPosition(transform, positionOut);
        break;
    case 1:
        EfxTransform_EvaluateLinearPathSecondPosition(transform, positionOut);
        break;
    case 2:
        EfxTransform_EvaluateThreePointPathSecondPosition(transform, positionOut);
        break;
    case 3:
        EfxTransform_EvaluateFourPointPathSecondPosition(transform, positionOut);
        break;
    }
}
