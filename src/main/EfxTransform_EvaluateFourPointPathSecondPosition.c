#include "efx_transform_attachment.h"

void EfxTransform_EvaluateFourPointPathSecondPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    EfxMultiPointPathResourcePrefix *resource = (EfxMultiPointPathResourcePrefix *)transform->resource;

    Curve_EvaluateAttachedPosition(&resource->secondAttachment, transform, &((EfxTwoAttachmentTransformState *)transform)->secondAttachment, positionOut);
}
