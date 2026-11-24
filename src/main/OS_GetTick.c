#include "types.h"
extern u32 data_0211ecfc[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
u64 OS_GetTick(void) {
    u32 irq;
    volatile u16 cnt;
    volatile u64 hi;
    irq = OS_DisableInterrupts();
    cnt = *(vu16 *)0x04000100;
    hi = (*(volatile u64 *)(data_0211ecfc + 2)) & 0x0000ffffffffffffULL;
    if ((*(vu32 *)0x04000214 & 8) && !(cnt & 0x8000)) {
        hi++;
    }
    OS_RestoreInterrupts(irq);
    return (hi << 16) | cnt;
}
