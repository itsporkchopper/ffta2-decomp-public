#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void MI_WaitDma(u32);
extern void OSi_EnterDmaCallback(u32, void (*)(u32), u32);
extern void MIi_DmaSetParams_noInt(u32, u32, u32, u32);
void MI_DmaFill32Async(u32 dmaNo, u32 destination, u32 data, u32 size, void (*callback)(u32), u32 arg) {
    u32 savedInterrupts;
    if (size == 0) {
        if (callback != 0) {
            callback(arg);
        }
        return;
    }
    MI_WaitDma(dmaNo);
    if (callback != 0) {
        OSi_EnterDmaCallback(dmaNo, callback, arg);
        savedInterrupts = OS_DisableInterrupts();
        *(vu32 *)(0x40000e0 + dmaNo * 4) = data;
        MIi_DmaSetParams_noInt(dmaNo, 0x40000e0 + dmaNo * 4, destination, (size >> 2) | 0xc5000000);
        OS_RestoreInterrupts(savedInterrupts);
    } else {
        savedInterrupts = OS_DisableInterrupts();
        *(vu32 *)(0x40000e0 + dmaNo * 4) = data;
        MIi_DmaSetParams_noInt(dmaNo, 0x40000e0 + dmaNo * 4, destination, (size >> 2) | 0x85000000);
        OS_RestoreInterrupts(savedInterrupts);
    }
}
