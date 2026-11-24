#include "types.h"

extern void MI_CpuFill8(void *p, s32 a, s32 b);
extern u8 data_021325f0[];

void func_0210d020(void)
{
    MI_CpuFill8(data_021325f0, 0, 0x40);
}
