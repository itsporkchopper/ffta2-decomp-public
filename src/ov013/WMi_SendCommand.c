#include "types.h"

typedef char *va_list;
#define va_start(ap, p) ((ap) = (va_list)(((u32)&(p)) & ~3) + 4)
#define va_arg(ap, t) (*(t *)(((ap) += 4) - 4))

extern u16 *WmGetCommandBuffer4Arm7(void);
extern void DC_StoreRange(void *p, u32 n);
extern s32 PXI_SendWordByFifo(s32 a, void *b, s32 c);
extern void OS_SendMessage(void *a, void *b, s32 c);
extern u8 bufMsgQ[];

#pragma opt_lifetimes off
s32 WMi_SendCommand(u16 id, u16 argumentCount, ...)
{
    va_list arguments; u16 *commandBuffer; s32 argumentIndex; s32 fifoResult;
    if ((commandBuffer = WmGetCommandBuffer4Arm7()) == 0) return 8;
    commandBuffer[0] = id;
    va_start(arguments, argumentCount);
    for (argumentIndex = 0; argumentIndex < argumentCount; argumentIndex++) ((u32 *)commandBuffer)[argumentIndex + 1] = va_arg(arguments, u32);
    DC_StoreRange(commandBuffer, 0x100);
    fifoResult = PXI_SendWordByFifo(10, commandBuffer, 0);
    OS_SendMessage(bufMsgQ, commandBuffer, 1);
    if (fifoResult < 0) return 8;
    return 2;
}
