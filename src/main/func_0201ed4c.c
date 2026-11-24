#include "types.h"

extern u8 gSoftResetControl[];
extern void MI_CpuFill8(u8 *p, u32 v, u32 n);
extern void func_0201ee98(u32 a);

void func_0201ed4c(void)
{
    MI_CpuFill8(gSoftResetControl, 0, 4);
    func_0201ee98(0);
}
