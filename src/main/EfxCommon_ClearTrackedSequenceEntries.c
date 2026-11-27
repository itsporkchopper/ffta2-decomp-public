#include "types.h"

extern u8 gEfxTrackedSequenceEntries[];
extern void MI_CpuFill8(void *, u32, u32);

void EfxCommon_ClearTrackedSequenceEntries(void)
{
    MI_CpuFill8(gEfxTrackedSequenceEntries, 0, 0x20);
}
