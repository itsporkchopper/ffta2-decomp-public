#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void MIi_DmaSetParams_wait_noInt(u32, u32, u32, u32);
void MI_DmaFill32(u32 ch, u32 dst, u32 val, u32 size) {
    vu32 *controlRegister;
    u32 savedInterrupts;
    if (size == 0) {
        return;
    }
    controlRegister = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*controlRegister & 0x80000000) {}
    savedInterrupts = OS_DisableInterrupts();
    *(vu32 *)(0x40000e0 + ch * 4) = val;
    MIi_DmaSetParams_wait_noInt(ch, 0x40000e0 + ch * 4, dst, (size >> 2) | 0x85000000);
    OS_RestoreInterrupts(savedInterrupts);
    while (*controlRegister & 0x80000000) {}
}
