#include "efx_transform_attachment.h"

extern void Mem_FreeAny(void *ptr);

typedef struct {
    u8 pad[0x1fc];
    u32 firstTimedCommandSerial;
} EfxTransformReleaseInstanceView;

extern EfxTransformReleaseInstanceView *gEfxCurrentInstance;

void EfxTransform_ReleaseExceptCurrentAndKey(s32 serial)
{
    u16 serialLowHalfword = serial;
    u8 retainedKeyLowByte = *(u8 *)&serialLowHalfword;
    EfxTransformAttachmentState *transform = gEfxCurrentTransformList->head;
    EfxTransformAttachmentState *nextTransform;
    u8 keyLowByte;
    goto cond;
body:
    nextTransform = transform->next;
    keyLowByte = *(const u8 *)&transform->key;
    if (keyLowByte != gEfxCurrentInstance->firstTimedCommandSerial && keyLowByte != retainedKeyLowByte) {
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
