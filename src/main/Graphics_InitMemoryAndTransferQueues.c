#include "types.h"

extern void func_020833e0(void);
extern void GX_SetBankForLCDC(u32 a);
extern void MIi_CpuClearFast(u32 a, u32 b, u32 c);
extern void GX_DisableBankForLCDC(void);

void Graphics_InitMemoryAndTransferQueues(void)
{
    func_020833e0();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, 0x6800000, 0xa4000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0xc0, 0x7000000, 0x400);
    MIi_CpuClearFast(0, 0x5000000, 0x400);
    MIi_CpuClearFast(0xc0, 0x7000400, 0x400);
    MIi_CpuClearFast(0, 0x5000400, 0x400);
}
