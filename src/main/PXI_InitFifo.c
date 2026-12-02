#include "pxi_fifo_callbacks.h"
extern u16 gPxiFifoInitialized;
PxiFifoReceiveCallback FifoRecvCallbackTable[PXI_FIFO_TAG_COUNT];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_ResetRequestIrqMask(u32);
extern void OS_SetIrqFunction(u32, void *);
extern void OS_EnableIrqMask(u32);
extern void PXIi_HandlerRecvFifoNotEmpty(void);
void PXI_InitFifo(void) {
    u32 savedInterrupts = OS_DisableInterrupts();
    if (gPxiFifoInitialized == 0) {
        u8 *systemWork = (u8 *)0x27ffc00;
        vu16 *pxiSync = (vu16 *)0x4000180;
        s32 i;
        s32 timeout;
        u32 syncValue;
        s32 syncRounds;
        gPxiFifoInitialized = 1;
        *(u32 *)(systemWork + 0x388) = 0;
        for (i = 0; i < PXI_FIFO_TAG_COUNT; i++) FifoRecvCallbackTable[i] = 0;
        *(vu16 *)0x4000184 = 0xc408;
        OS_ResetRequestIrqMask(0x40000);
        OS_SetIrqFunction(0x40000, PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(0x40000);
        syncRounds = 0;
        for (;;) {
            syncValue = *pxiSync & 0xf;
            *pxiSync = syncValue << 8;
            if (syncValue == 0 && syncRounds > 4) break;
            timeout = 1000;
            while ((*pxiSync & 0xf) == syncValue) {
                if (timeout <= 0) {
                    syncRounds = 0;
                    break;
                }
                timeout--;
            }
            syncRounds++;
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
}
