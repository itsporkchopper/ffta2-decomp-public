#include "types.h"

extern u8 data_02128030[];
extern void MI_CpuFill8(void *, u32, u32);

void EfxCommon_ClearTrackedSequenceEntries(void)
{
    MI_CpuFill8(data_02128030, 0, 0x20);
}
