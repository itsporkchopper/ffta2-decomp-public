#include "types.h"

extern u32 data_021326d4;
extern void ItemInfo_RequestRefresh();
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void func_02111788(void)
{
    if (data_021326d4 != 0) {
        ItemInfo_RequestRefresh();
    }
    MI_CpuFill8(&data_021326d4, 0, 0x14);
}
