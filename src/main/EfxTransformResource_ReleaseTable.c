#include "efx_resource_group.h"

extern void Mem_FreeAny(void *ptr);
extern void EfxTransformResource_ClearTable(void);


void EfxTransformResource_ReleaseTable(void)
{
    if (gEfxCurrentResourceGroup->usesBoundResourceBlocks) {
        if (gEfxCurrentResourceGroup->packedTransformBlock != 0) {
            Mem_FreeAny(gEfxCurrentResourceGroup->packedTransformBlock);
            gEfxCurrentResourceGroup->packedTransformBlock = 0;
        }
    } else {
        EfxTransformResource_ClearTable();
    }
    Mem_FreeAny(gEfxCurrentTransformResourceTableSlot->resources);
}
