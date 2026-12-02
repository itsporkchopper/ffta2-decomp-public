#include "efx_transform_attachment.h"

s32 Curve_EvaluateAttachedPosition(CurveAttachmentDescriptor *descriptor, EfxTransformAttachmentState *transform,
    EfxAttachmentPositionCache *cache, EfxElementVec4 *positionOut)
{
    return Curve_EvaluateAttachedPositionCore(descriptor, transform, cache, positionOut);
}
