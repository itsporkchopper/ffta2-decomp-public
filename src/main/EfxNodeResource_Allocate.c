#include "types.h"
#include "efx_node.h"

extern void Mem_FreeAny(void *ptr);
extern EfxNodeResource *Mem_AllocByCategory(s32 size, s32 z);

EfxNodeResource *EfxNodeResource_Allocate(u32 resourceId, u8 kindSelector, s32 payloadBytes)
{
    EfxNodeResource *resource;
    EfxNodeResourceTableView *tableState;
    if (resourceId != 0) {
        if (gEfxCurrentNodeResourceTableSlot->resources[resourceId] != 0) {
            Mem_FreeAny(gEfxCurrentNodeResourceTableSlot->resources[resourceId]);
            gEfxCurrentNodeResourceTableSlot->resources[resourceId] = 0;
        }
        goto alloc;
    }
    resourceId = 1;
    tableState = gEfxCurrentNodeResourceTableSlot;
    goto c;
b:
    if (tableState->resources[resourceId] != 0) goto inc;
alloc:
    resource = Mem_AllocByCategory(payloadBytes, 0);
    if (resource == 0) return 0;
    resource->emitterKind = kindSelector;
    resource->id = resourceId;
    gEfxCurrentNodeResourceTableSlot->resources[resourceId] = resource;
    return resource;
inc:
    resourceId++;
c:
    if ((s32)resourceId < EFX_NODE_RESOURCE_TABLE_SLOTS) goto b;
    return 0;
}
