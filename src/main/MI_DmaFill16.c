#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void MIi_DmaSetParams_wait_noInt(u32, u32, u32, u32);
void MI_DmaFill16(u32 dmaNo, u32 destination, u32 data, u32 size) {
    vu32 *dmaControl;
    u32 savedInterrupts;
    if (size == 0) {
        return;
    }
    dmaControl = (vu32 *)(0x40000b0 + (dmaNo * 3 + 2) * 4);
    while (*dmaControl & 0x80000000) {}
    savedInterrupts = OS_DisableInterrupts();
    *(vu32 *)(0x40000e0 + dmaNo * 4) = data;
    MIi_DmaSetParams_wait_noInt(dmaNo, 0x40000e0 + dmaNo * 4, destination, (size >> 1) | 0x81000000);
    OS_RestoreInterrupts(savedInterrupts);
    while (*dmaControl & 0x80000000) {}
}
