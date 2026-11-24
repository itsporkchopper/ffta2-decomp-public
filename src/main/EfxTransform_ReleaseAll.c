#include "types.h"

extern void Mem_FreeAny(void *p);

typedef struct { u8 *head; u32 tail; } G;
extern G *gEfxCurrentTransformList;

void EfxTransform_ReleaseAll(void)
{
    u8 *transform = gEfxCurrentTransformList->head;
    u8 *nextTransform;
    goto cond;
body:
    nextTransform = *(u8 **)(transform + 0xe8);
    Mem_FreeAny(transform);
    transform = nextTransform;
cond:
    if (transform != 0) goto body;
    gEfxCurrentTransformList->head = 0;
    gEfxCurrentTransformList->tail = 0;
}
