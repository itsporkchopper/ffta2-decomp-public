#include "efx_transform_attachment.h"

#pragma opt_lifetimes off
void EfxTransform_UpdateAll(s32 deltaFx12)
{
    EfxTransformAttachmentState *transform;
    EfxTransformAttachmentState *nextTransform;
    transform = gEfxCurrentTransformList->head;
    goto c1;
b1:
    nextTransform = transform->next;
    transform->curvesUpdated = 0;
    transform = nextTransform;
c1:
    if (transform != 0) goto b1;
    transform = gEfxCurrentTransformList->head;
    goto c2;
b2:
    nextTransform = transform->next;
    if (transform->curvesUpdated == 0) EfxTransform_Update(transform, deltaFx12);
    transform = nextTransform;
c2:
    if (transform != 0) goto b2;
}
