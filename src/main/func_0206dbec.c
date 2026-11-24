#include "types.h"
extern u8 *func_020672ec(void);
extern void func_020ecd34(u8 *);
extern void MI_CpuFill8(u8 *, u32, u32);
void func_0206dbec(void)
{
    if (*(u16 *)(func_020672ec() + 0xc5e0) == 0) return;
    func_020ecd34(func_020672ec() + 0xc5e0);
    MI_CpuFill8(func_020672ec() + 0xc5e0, 0, 0x148);
}
