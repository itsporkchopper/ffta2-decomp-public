#include "efx_transform_attachment.h"

s32 EfxTransform_EvaluateThreePointPathFirstPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut)
{
    EfxMultiPointPathResourcePrefix *resource = (EfxMultiPointPathResourcePrefix *)transform->resource;

    return Curve_EvaluateAttachedPosition(&resource->firstAttachment, transform, &transform->firstAttachment, positionOut);
}
