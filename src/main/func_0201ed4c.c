#include "types.h"

extern u8 data_02126020[];
extern void MI_CpuFill8(u8 *p, u32 v, u32 n);
extern void func_0201ee98(u32 a);

void func_0201ed4c(void)
{
    MI_CpuFill8(data_02126020, 0, 4);
    func_0201ee98(0);
}
