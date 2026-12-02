#include "efx_resource_group.h"

extern void Mem_FreeAny(void *ptr);
extern void EfxElementResource_ClearTable(void);


void EfxElementResource_ReleaseTable(void)
{
    if (gEfxCurrentResourceGroup->usesBoundResourceBlocks) {
        if (!gEfxCurrentResourceGroup->borrowsNodeAndElementBlocks) {
            if (gEfxCurrentResourceGroup->packedElementBlock != 0) {
                Mem_FreeAny(gEfxCurrentResourceGroup->packedElementBlock);
            }
        }
        gEfxCurrentResourceGroup->packedElementBlock = 0;
    } else {
        EfxElementResource_ClearTable();
    }
    Mem_FreeAny(gEfxCurrentElementResourceTableSlot->resources);
}
