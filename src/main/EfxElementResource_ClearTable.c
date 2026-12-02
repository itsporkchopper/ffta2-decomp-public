#include "efx_element_resource.h"

extern void Mem_FreeAny(void *ptr);


void EfxElementResource_ClearTable(void)
{
    s32 resourceIndex;
    if (gEfxCurrentElementResourceTableSlot->resources == 0) return;
    resourceIndex = 1;
    goto cond;
body:
    if (gEfxCurrentElementResourceTableSlot->resources[resourceIndex] != 0) {
        Mem_FreeAny(gEfxCurrentElementResourceTableSlot->resources[resourceIndex]);
        gEfxCurrentElementResourceTableSlot->resources[resourceIndex] = 0;
    }
    resourceIndex++;
cond:
    if (resourceIndex < EFX_ELEMENT_RESOURCE_TABLE_SLOTS) goto body;
}
