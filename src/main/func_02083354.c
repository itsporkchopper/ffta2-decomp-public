#include "types.h"
extern void MI_CpuFill8(void *, u32, u32);
extern void func_02007b10(void);
extern void DC_WaitWriteBufferEmpty(void);
extern u8 data_0212b0a0[];
extern u8 data_02129aa0[];
void func_02083354(void)
{
    MI_CpuFill8(data_0212b0a0, 0, 0x3400);
    MI_CpuFill8(data_02129aa0, 0, 0x1600);
    func_02007b10();
    DC_WaitWriteBufferEmpty();
}
