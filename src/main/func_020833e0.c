#include "types.h"
extern u8 *Mem_AllocSigned(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void GraphicsTransferQueue_Reset(void *);
extern u8 *data_0212e4a4;
void func_020833e0(void)
{
    data_0212e4a4 = Mem_AllocSigned(3, 0x122c);
    MI_CpuFill8(data_0212e4a4, 0, 0x122c);
    data_0212e4a4[0x804] = 0x80;
    GraphicsTransferQueue_Reset(data_0212e4a4);
    data_0212e4a4[0x100c] = 0x80;
    GraphicsTransferQueue_Reset(data_0212e4a4 + 0x808);
    *(u16 *)(data_0212e4a4 + 0x1210) = 0;
}
