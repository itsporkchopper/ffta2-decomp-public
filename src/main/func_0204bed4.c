#include "types.h"

extern u8 data_021299d0[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_0204b738(void);

void func_0204bed4(void)
{
    MI_CpuFill8(data_021299d0, 0, 12);
    func_0204b738();
}
