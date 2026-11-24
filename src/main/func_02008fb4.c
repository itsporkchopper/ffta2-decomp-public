#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void MIi_DmaSetParams_wait_noInt(u32, u32, u32, u32);
void func_02008fb4(u32 ch, u32 dst, u32 val, u32 size) {
    vu32 *ctl;
    u32 irq;
    if (size == 0) {
        return;
    }
    ctl = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*ctl & 0x80000000) {}
    irq = OS_DisableInterrupts();
    *(vu32 *)(0x40000e0 + ch * 4) = val;
    MIi_DmaSetParams_wait_noInt(ch, 0x40000e0 + ch * 4, dst, (size >> 1) | 0x81000000);
    OS_RestoreInterrupts(irq);
    while (*ctl & 0x80000000) {}
}
