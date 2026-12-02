#include "efx_element_resource.h"

extern void Mem_FreeAny(void *ptr);
extern void *Mem_AllocByCategory(s32 size, s32 category);


EfxElementResource *EfxElementResource_Allocate(s32 resourceIndex, s32 kindSelector, s32 payloadBytes)
{
    EfxElementResource *resource;
    if (resourceIndex != 0) {
        if (gEfxCurrentElementResourceTableSlot->resources[resourceIndex] != 0) {
            Mem_FreeAny(gEfxCurrentElementResourceTableSlot->resources[resourceIndex]);
            gEfxCurrentElementResourceTableSlot->resources[resourceIndex] = 0;
        }
    } else {
        resourceIndex = 1;
        goto cond;
body:
        if (gEfxCurrentElementResourceTableSlot->resources[resourceIndex] != 0) goto next;
    }
    resource = Mem_AllocByCategory(payloadBytes, 0);
    if (resource == 0) return 0;
    resource->kind = kindSelector;
    resource->id = resourceIndex;
    gEfxCurrentElementResourceTableSlot->resources[resourceIndex] = resource;
    return resource;
next:
    resourceIndex++;
cond:
    if (resourceIndex < EFX_ELEMENT_RESOURCE_TABLE_SLOTS) goto body;
    return 0;
}
