#include "efx_transform_attachment.h"

s32 EfxTransform_EvaluateLinearPathSecondPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    EfxLinearPathResourcePrefix *resource = (EfxLinearPathResourcePrefix *)transform->resource;

    return Curve_EvaluateAttachedPosition(&resource->secondAttachment, transform, &((EfxTwoAttachmentTransformState *)transform)->secondAttachment, positionOut);
}
