#include "efx_transform_attachment.h"

u32 EfxTransform_UpdateCurves(EfxTransformAttachmentState *transform, s32 positionDeltaFx12)
{
    EfxElementVec4 trackedPosition;
    EfxElementVec4 position;
    EfxElementVec4 rotation;
    EfxElementVec4 scale;
    EfxTransformResourcePrefix *resource;
    transform->positionFx12 = (transform->positionFx12 + positionDeltaFx12) & 0x7fffffff;
    transform->positionWhole = transform->positionFx12 >> 12;
    transform->positionWhole -= transform->resource->curvePositionOffset;
    resource = transform->resource;
    if (resource->curvePositionLimit != 0) {
        if ((u32)transform->positionWhole > resource->curvePositionLimit) return 0;
    }
    if (resource->orientationMode != 0) {
        trackedPosition = Curve_EvaluateVector(&resource->position, transform->positionWhole);
        if (transform->positionWhole != 0) {
            if (trackedPosition.x != transform->position.x || trackedPosition.y != transform->position.y
                    || trackedPosition.z != transform->position.z) {
                transform->previousPosition = transform->position;
                transform->position = trackedPosition;
            }
        } else {
            transform->position = trackedPosition;
            transform->previousPosition = trackedPosition;
            transform->basisReference.x = 0;
            transform->basisReference.y = 0x1000;
            transform->basisReference.z = 0;
        }
    } else {
        position = Curve_EvaluateVector(&resource->position, transform->positionWhole);
        transform->position = position;
    }
    rotation = Curve_EvaluateVector(&transform->resource->rotation, transform->positionWhole);
    transform->rotation = rotation;
    scale = Curve_EvaluateVector(&transform->resource->scale, transform->positionWhole);
    transform->scale = scale;
    transform->curvesUpdated = 1;
    return 1;
}
