#include "types.h"

extern u8 data_02130f98[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void func_020b4cec(void)
{
    MI_CpuFill8(data_02130f98, 0, 0x30);
}
