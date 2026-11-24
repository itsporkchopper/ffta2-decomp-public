#include "types.h"

extern void *func_020427b8(u32);
extern void MI_CpuFill8(void *, u32, u32);

void *func_0207b874(void)
{
    void *p = func_020427b8(0x20);
    MI_CpuFill8(p, 0, 0x20);
    return p;
}
