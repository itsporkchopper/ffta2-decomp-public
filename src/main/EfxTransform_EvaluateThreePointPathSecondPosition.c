#include "efx_transform_attachment.h"

s32 EfxTransform_EvaluateThreePointPathSecondPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    EfxMultiPointPathResourcePrefix *resource = (EfxMultiPointPathResourcePrefix *)transform->resource;

    return Curve_EvaluateAttachedPosition(&resource->secondAttachment, transform, &((EfxTwoAttachmentTransformState *)transform)->secondAttachment, positionOut);
}
