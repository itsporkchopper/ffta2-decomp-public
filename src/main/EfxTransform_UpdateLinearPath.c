#include "efx_transform_attachment.h"


extern s32 Curve_EvaluateChannel(EfxCurve *channel, s32 evaluationIndex);
extern void Vec3_SubtractInPlace(void *a, void *b);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 k);
extern void Vec3_AddTo(void *a, void *b);

s32 EfxTransform_UpdateLinearPath(EfxTwoAttachmentTransformState *transform, s32 delta)
{
    EfxLinearPathResourcePrefix *resource = (EfxLinearPathResourcePrefix *)transform->base.resource;
    s32 weight;
    EfxElementVec4 startPoint;
    EfxElementVec4 endPoint;
    if (EfxTransform_UpdateCurves(&transform->base, delta) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(&resource->firstAttachment, &transform->base,
            &transform->base.firstAttachment, &startPoint) == 0) return 0;
    if (Curve_EvaluateAttachedPosition(&resource->secondAttachment, &transform->base,
            &transform->secondAttachment, &endPoint) == 0) return 0;
    weight = Curve_EvaluateChannel(&resource->weight, transform->base.positionWhole);
    Vec3_SubtractInPlace(&endPoint, &startPoint);
    Vec3_MultiplyFx32InPlace(&endPoint, weight);
    Vec3_AddTo(&startPoint, &endPoint);
    EfxTransform_BuildMatrices(&transform->base, &startPoint);
    return 1;
}
