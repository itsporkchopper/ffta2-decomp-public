#include "types.h"

extern u8 gTextObjectLists[];
extern void func_0204be40(void);
extern void func_0204be6c(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void func_0204beb0(void)
{
    func_0204be40();
    func_0204be6c();
    MI_CpuFill8(gTextObjectLists, 0, 12);
}
