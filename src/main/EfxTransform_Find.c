#include "efx_transform_attachment.h"

EfxTransformAttachmentState *EfxTransform_Find(u32 key, u32 resourceId)
{
    EfxTransformAttachmentState *transform = gEfxCurrentTransformList->head;
    goto cond;
body:
    {
        EfxTransformAttachmentState *nextTransform = transform->next;
        if (transform->key == key && transform->resource->resourceId == resourceId) return transform;
        transform = nextTransform;
    }
cond:
    if (transform != 0) goto body;
    return 0;
}
