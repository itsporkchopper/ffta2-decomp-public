#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void MI_WaitDma(u32);
extern void OSi_EnterDmaCallback(u32, void (*)(u32), u32);
extern void MIi_DmaSetParams_noInt(u32, u32, u32, u32);
void func_020090a0(u32 ch, u32 dst, u32 val, u32 size, void (*cb)(u32), u32 arg) {
    u32 irq;
    if (size == 0) {
        if (cb != 0) {
            cb(arg);
        }
        return;
    }
    MI_WaitDma(ch);
    if (cb != 0) {
        OSi_EnterDmaCallback(ch, cb, arg);
        irq = OS_DisableInterrupts();
        *(vu32 *)(0x40000e0 + ch * 4) = val;
        MIi_DmaSetParams_noInt(ch, 0x40000e0 + ch * 4, dst, (size >> 2) | 0xc5000000);
        OS_RestoreInterrupts(irq);
    } else {
        irq = OS_DisableInterrupts();
        *(vu32 *)(0x40000e0 + ch * 4) = val;
        MIi_DmaSetParams_noInt(ch, 0x40000e0 + ch * 4, dst, (size >> 2) | 0x85000000);
        OS_RestoreInterrupts(irq);
    }
}
