#include "efx_transform_attachment.h"

extern s32 Curve_EvaluateChannel(EfxCurve *channel, s32 evaluationIndex);

s32 EfxTransform_InitFourPointPath(EfxFourPointPathTransformState *transform)
{
    EfxFourPointPathResourcePrefix *resource = (EfxFourPointPathResourcePrefix *)transform->attachments.base.resource;

    if (resource->firstControlPoint.useInitialAngle) {
        transform->initialFirstControlPointAngle = Curve_EvaluateChannel(&resource->firstControlPoint.angle, 0);
    }
    if (resource->secondControlPoint.useInitialAngle) {
        transform->initialSecondControlPointAngle = Curve_EvaluateChannel(&resource->secondControlPoint.angle, 0);
    }
    Curve_InitAttachedPositionState(&transform->attachments.base.firstAttachment, transform->attachments.base.key);
    Curve_InitAttachedPositionState(&transform->attachments.secondAttachment, transform->attachments.base.key);
    return EfxTransform_UpdateFourPointPath(transform, 0);
}
