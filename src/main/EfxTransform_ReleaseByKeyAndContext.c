#include "efx_transform_attachment.h"

extern void Mem_FreeAny(void *ptr);

void EfxTransform_ReleaseByKeyAndContext(u32 key, s32 contextIndex)
{
    EfxTransformAttachmentState *transform = gEfxCurrentTransformList->head;
    EfxTransformAttachmentState *nextTransform;
    goto cond;
body:
    nextTransform = transform->next;
    if (transform->key == key && transform->contextIndex == contextIndex) {
        if (transform->prev != 0) transform->prev->next = nextTransform;
        else gEfxCurrentTransformList->head = nextTransform;
        if (nextTransform != 0) nextTransform->prev = transform->prev;
        else gEfxCurrentTransformList->tail = transform->prev;
        Mem_FreeAny(transform);
    }
    transform = nextTransform;
cond:
    if (transform != 0) goto body;
}
