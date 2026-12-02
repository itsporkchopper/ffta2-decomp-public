#include "efx_transform_attachment.h"

extern void Mem_FreeAny(void *ptr);
extern u8 *Mem_AllocByCategory(s32 signedSize, s32 category);

EfxTransformResourcePrefix *EfxTransformResource_Allocate(s32 resourceIndex, u8 pathKind, s32 sizeBytes)
{
    EfxTransformResourcePrefix *resource;
    EfxTransformResourceTableView *tableState;
    if (resourceIndex != 0) {
        if (gEfxCurrentTransformResourceTableSlot->resources[resourceIndex] != 0) {
            Mem_FreeAny(gEfxCurrentTransformResourceTableSlot->resources[resourceIndex]);
            gEfxCurrentTransformResourceTableSlot->resources[resourceIndex] = 0;
        }
        goto alloc;
    } else {
        resourceIndex = 1;
        tableState = gEfxCurrentTransformResourceTableSlot;
        goto cond;
    body:
        if (tableState->resources[resourceIndex] != 0) goto inc;
    alloc:
        resource = (EfxTransformResourcePrefix *)Mem_AllocByCategory(sizeBytes, 0);
        if (resource == 0) return 0;
        resource->pathKind = pathKind;
        resource->resourceId = resourceIndex;
        gEfxCurrentTransformResourceTableSlot->resources[resourceIndex] = resource;
        return resource;
    inc:
        resourceIndex++;
    cond:
        if (resourceIndex < EFX_TRANSFORM_RESOURCE_COUNT) goto body;
        return 0;
    }
}
