#include "types.h"
extern u8 data_021299e8;
extern u8 data_021299f4[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void func_02057430(void)
{
    data_021299e8 = 0;
    MI_CpuFill8(data_021299f4, 0, 0x18);
}
