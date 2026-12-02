#include "efx_transform_attachment.h"

void EfxTransform_ReplaceResourceReferences(EfxTransformResourcePrefix *oldResource, EfxTransformResourcePrefix *newResource)
{
    EfxTransformAttachmentState *transform = gEfxCurrentTransformList->head;
    EfxTransformAttachmentState *nextTransform;
    goto cond;
body:
    nextTransform = transform->next;
    if (transform->resource == oldResource) transform->resource = newResource;
    transform = nextTransform;
cond:
    if (transform != 0) goto body;
}
