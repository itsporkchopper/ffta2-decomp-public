#include "efx_transform_attachment.h"

extern s32 Curve_EvaluateChannel(EfxCurve *channel, s32 evaluationIndex);

s32 EfxTransform_InitThreePointPath(EfxThreePointPathTransformState *transform)
{
    EfxThreePointPathResourcePrefix *resource = (EfxThreePointPathResourcePrefix *)transform->attachments.base.resource;

    if (resource->controlPoint.useInitialAngle) {
        transform->initialControlPointAngle = Curve_EvaluateChannel(&resource->controlPoint.angle, 0);
    }
    Curve_InitAttachedPositionState(&transform->attachments.base.firstAttachment, transform->attachments.base.key);
    Curve_InitAttachedPositionState(&transform->attachments.secondAttachment, transform->attachments.base.key);
    return EfxTransform_UpdateThreePointPath(transform, 0);
}
