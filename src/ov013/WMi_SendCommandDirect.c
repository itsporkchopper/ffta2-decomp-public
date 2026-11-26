#include "types.h"

extern u16 *WmGetCommandBuffer4Arm7(void);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void DC_StoreRange(void *p, u32 n);
extern s32 PXI_SendWordByFifo(s32 a, void *b, s32 c);
extern void OS_SendMessage(void *a, void *b, s32 c);
extern u8 bufMsgQ[];

s32 WMi_SendCommandDirect(void *commandData, u32 commandLength)
{
    u16 *commandBuffer;
    s32 fifoResult;
    commandBuffer = WmGetCommandBuffer4Arm7();
    if (commandBuffer == 0) return 8;
    MI_CpuCopy8(commandData, commandBuffer, commandLength);
    DC_StoreRange(commandBuffer, commandLength);
    fifoResult = PXI_SendWordByFifo(10, commandBuffer, 0);
    OS_SendMessage(bufMsgQ, commandBuffer, 1);
    if (fifoResult < 0) return 8;
    return 2;
}
