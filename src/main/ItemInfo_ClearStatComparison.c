#include "types.h"

extern u32 gItemInfoStatComparison;
extern void ItemInfo_RequestRefresh();
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void ItemInfo_ClearStatComparison(void)
{
    if (gItemInfoStatComparison != 0) {
        ItemInfo_RequestRefresh();
    }
    MI_CpuFill8(&gItemInfoStatComparison, 0, 0x14);
}
