#include "efx_transform_attachment.h"

extern void Mem_FreeAny(void *ptr);

void EfxTransform_ReleaseAll(void)
{
    EfxTransformAttachmentState *transform = gEfxCurrentTransformList->head;
    EfxTransformAttachmentState *nextTransform;
    goto cond;
body:
    nextTransform = transform->next;
    Mem_FreeAny(transform);
    transform = nextTransform;
cond:
    if (transform != 0) goto body;
    gEfxCurrentTransformList->head = 0;
    gEfxCurrentTransformList->tail = 0;
}
