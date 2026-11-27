#include "types.h"
extern u8 data_021298b0[];
extern void MI_CpuCopy8(void *dst, void *src, s32 n);
void Battle_CopyUnitWindowSelectionDescriptor(void *src, s32 i)
{
    MI_CpuCopy8(data_021298b0 + i * 16, src, 8);
}
