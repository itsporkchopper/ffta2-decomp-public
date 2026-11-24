#include "types.h"

extern void *Mem_AllocByCategory(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 a, s32 b);
extern void **data_02128b74;

void EfxElementResource_InitTable(void)
{
    data_02128b74[0] = Mem_AllocByCategory(0x200, 0);
    MI_CpuFill8(data_02128b74[0], 0, 0x200);
}
