#include "efx_node.h"

extern void *Mem_AllocByCategory(s32 signedSize, s32 category);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void EfxNodeResource_InitTable(void)
{
    EfxNodeResourceTableView *tableState;
    EfxNodeResource **resourceTable = Mem_AllocByCategory(0x200, 0);
    tableState = gEfxCurrentNodeResourceTableSlot;
    tableState->resources = resourceTable;
    MI_CpuFill8(gEfxCurrentNodeResourceTableSlot->resources, 0, 0x200);
}
