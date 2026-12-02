#include "efx_element_resource.h"

extern void *Mem_AllocByCategory(s32 signedSize, s32 category);
extern void MI_CpuFill8(void *p, s32 a, s32 b);

void EfxElementResource_InitTable(void)
{
    gEfxCurrentElementResourceTableSlot->resources = Mem_AllocByCategory(0x200, 0);
    MI_CpuFill8(gEfxCurrentElementResourceTableSlot->resources, 0, 0x200);
}
