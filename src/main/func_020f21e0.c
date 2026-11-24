#include "types.h"
extern u8 *func_020cb288(void);
extern void *func_020f21b8(u32 i);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
void func_020f21e0(u32 i)
{
    u8 *q = func_020cb288();
    void *p = func_020f21b8(i);
    if (*q == 3) MI_CpuFill8(p, 0, 4);
}
