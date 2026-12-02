#include "efx_transform_attachment.h"

s32 EfxTransform_EvaluateLinearPathFirstPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    EfxLinearPathResourcePrefix *resource = (EfxLinearPathResourcePrefix *)transform->resource;

    return Curve_EvaluateAttachedPosition(&resource->firstAttachment, transform, &transform->firstAttachment, positionOut);
}
