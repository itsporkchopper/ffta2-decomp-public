#include "efx_transform_attachment.h"

void EfxTransform_EvaluateFourPointPathFirstPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    EfxMultiPointPathResourcePrefix *resource = (EfxMultiPointPathResourcePrefix *)transform->resource;

    Curve_EvaluateAttachedPosition(&resource->firstAttachment, transform, &transform->firstAttachment, positionOut);
}
