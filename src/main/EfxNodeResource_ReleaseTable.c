#include "efx_resource_group.h"

extern void Mem_FreeAny(void *ptr);
extern void EfxNodeResource_ClearTable(void);

void EfxNodeResource_ReleaseTable(void)
{
    EfxResourceGroup *resourceGroup = gEfxCurrentResourceGroup;
    if (resourceGroup->usesBoundResourceBlocks) {
        if (!resourceGroup->borrowsNodeAndElementBlocks && resourceGroup->packedNodeBlock != 0) Mem_FreeAny(resourceGroup->packedNodeBlock);
        gEfxCurrentResourceGroup->packedNodeBlock = 0;
    } else {
        EfxNodeResource_ClearTable();
    }
    Mem_FreeAny(gEfxCurrentNodeResourceTableSlot->resources);
}
