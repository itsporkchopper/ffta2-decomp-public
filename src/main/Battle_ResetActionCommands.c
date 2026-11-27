#include "types.h"
extern void MI_CpuFill8(void *, u32, u32);
void Battle_ResetActionCommands(u8 *self)
{
    MI_CpuFill8(self + 0xc4f4, 0, 0x90);
    *(u32 *)(self + 0xc92c) = 0;
}
