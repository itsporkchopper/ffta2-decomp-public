#include "types.h"
extern u8 *Mem_AllocSigned(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void GraphicsTransferQueue_Reset(void *);
extern u8 *gGraphicsTransferState;
void GraphicsTransferQueue_InitializeState(void)
{
    gGraphicsTransferState = Mem_AllocSigned(3, 0x122c);
    MI_CpuFill8(gGraphicsTransferState, 0, 0x122c);
    gGraphicsTransferState[0x804] = 0x80;
    GraphicsTransferQueue_Reset(gGraphicsTransferState);
    gGraphicsTransferState[0x100c] = 0x80;
    GraphicsTransferQueue_Reset(gGraphicsTransferState + 0x808);
    *(u16 *)(gGraphicsTransferState + 0x1210) = 0;
}
