#include "efx_node.h"

extern void Mem_FreeAny(s32 ptr);

void EfxNodeResource_ClearTable(void)
{
    s32 i;
    if (gEfxCurrentNodeResourceTableSlot->resources == 0) return;
    i = 1;
    goto c;
b:
    if (gEfxCurrentNodeResourceTableSlot->resources[i] != 0) {
        Mem_FreeAny((s32)gEfxCurrentNodeResourceTableSlot->resources[i]);
        gEfxCurrentNodeResourceTableSlot->resources[i] = 0;
    }
    i++;
c:
    if (i < EFX_NODE_RESOURCE_TABLE_SLOTS) goto b;
}
