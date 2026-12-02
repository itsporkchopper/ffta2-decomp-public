#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
void MI_StopDma(u32 ch) {
    u32 savedInterrupts = OS_DisableInterrupts();
    vu16 *controlRegister = (vu16 *)(0x40000b0 + (ch * 6 + 5) * 2);
    *controlRegister &= ~0x3a00;
    *controlRegister &= ~0x8000;
    *controlRegister;
    *controlRegister;
    if (ch == 0) {
        vu32 *dmaRegisters = (vu32 *)(0x40000b0 + ch * 12);
        dmaRegisters[0] = 0;
        dmaRegisters[1] = 0;
        dmaRegisters[2] = 0x81400001;
    }
    OS_RestoreInterrupts(savedInterrupts);
}
