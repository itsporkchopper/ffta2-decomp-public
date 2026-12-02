#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
void MI_WaitDma(u32 ch) {
    u32 savedInterrupts = OS_DisableInterrupts();
    vu32 *controlRegister = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*controlRegister & 0x80000000) {}
    if (ch == 0) {
        vu32 *dmaRegisters = (vu32 *)(0x40000b0 + ch * 12);
        dmaRegisters[0] = 0;
        dmaRegisters[1] = 0;
        dmaRegisters[2] = 0x81400001;
    }
    OS_RestoreInterrupts(savedInterrupts);
}
