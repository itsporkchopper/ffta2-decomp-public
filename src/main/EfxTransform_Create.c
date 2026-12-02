#include "efx_transform_attachment.h"

extern void *Mem_AllocTailByCategory(s32 size, s32 z);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

BOOL EfxTransform_Create(s32 resourceIndex, s32 unused, u32 key, s32 contextIndex,
    u8 attachmentTileX, u8 attachmentTileY)
{
    EfxTransformResourcePrefix *resource;
    EfxTransformAttachmentState *transform = 0;
    resource = gEfxCurrentTransformResourceTableSlot->resources[resourceIndex];
    if (resource == 0) return 0;
    switch (resource->pathKind) {
    case 0:
        transform = Mem_AllocTailByCategory(sizeof(EfxTransformAttachmentState), 0);
        MI_CpuFill8(transform, 0, sizeof(EfxTransformAttachmentState));
        break;
    case 1:
        transform = Mem_AllocTailByCategory(sizeof(EfxTwoAttachmentTransformState), 0);
        MI_CpuFill8(transform, 0, sizeof(EfxTwoAttachmentTransformState));
        break;
    case 2:
        transform = Mem_AllocTailByCategory(sizeof(EfxThreePointPathTransformState), 0);
        MI_CpuFill8(transform, 0, sizeof(EfxThreePointPathTransformState));
        break;
    case 3:
        transform = Mem_AllocTailByCategory(sizeof(EfxFourPointPathTransformState), 0);
        MI_CpuFill8(transform, 0, sizeof(EfxFourPointPathTransformState));
        break;
    }
    if (transform == 0) return 0;
    EfxTransform_Init(transform, attachmentTileX, attachmentTileY);
    transform->key = key;
    transform->contextIndex = contextIndex;
    transform->resource = resource;
    if (gEfxCurrentTransformList->tail != 0) gEfxCurrentTransformList->tail->next = transform;
    transform->prev = gEfxCurrentTransformList->tail;
    transform->next = 0;
    gEfxCurrentTransformList->tail = transform;
    if (gEfxCurrentTransformList->head == 0) gEfxCurrentTransformList->head = transform;
    if (EfxTransform_InitPath(transform) == 0) return 0;
    return 1;
}
