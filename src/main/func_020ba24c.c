#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);

void func_020ba24c(void *p)
{
    if (p == 0) return;
    MI_CpuFill8(p, 0, 0x48);
}
