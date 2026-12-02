#include "pxi_fifo_callbacks.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
void PXI_SetFifoRecvCallback(u32 i, u32 callback) {
    u32 irq = OS_DisableInterrupts();
    u32 *m = (u32 *)0x27ffc00;
    FifoRecvCallbackTable[i] = (PxiFifoReceiveCallback)callback;
    if (callback != 0) {
        m[0xe2] |= 1 << i;
    } else {
        m[0xe2] &= ~(1 << i);
    }
    OS_RestoreInterrupts(irq);
}
