#include "types.h"

extern u32 gSystemVBlankDeferredWorkRequested;
extern u8 gOsIrqHandlerTable[];
extern void GraphicsTransferQueue_ProcessVBlank(void);
extern void Wireless_TryBuildSendPacket(void);
extern void Bg_ApplySubScrollRegisters(void);
extern void DualScreen3D_SwapOnVBlank(void);
extern void System_WakeThreadsOnVBlank(void);

#pragma opt_propagation off
void System_HandleVBlank(void)
{
    if (gSystemVBlankDeferredWorkRequested != 0) {
        GraphicsTransferQueue_ProcessVBlank();
    }
    if (gSystemVBlankDeferredWorkRequested != 0) {
        gSystemVBlankDeferredWorkRequested = 0;
        Wireless_TryBuildSendPacket();
    }
    Bg_ApplySubScrollRegisters();
    DualScreen3D_SwapOnVBlank();
    ((u32 *)gOsIrqHandlerTable)[0xffe] |= 1;
    System_WakeThreadsOnVBlank();
}
