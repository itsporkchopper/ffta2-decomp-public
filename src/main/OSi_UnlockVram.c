#include "types.h"
extern u32 data_0211ed30;
extern u16 data_0211ed34[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern s32 func_02008dd4(u32);
void OSi_UnlockVram(u32 mask, u32 val) {
    u32 m;
    u32 irq;
    s32 n;
    irq = OS_DisableInterrupts();
    m = mask & data_0211ed30 & 0x1ff;
w:
    n = 31 - func_02008dd4(m);
    if (n >= 0) {
        u32 bit = ~(1 << n);
        m &= bit;
        if (val == data_0211ed34[n]) {
            data_0211ed34[n] = 0;
            data_0211ed30 &= bit;
        }
        goto w;
    }
    OS_RestoreInterrupts(irq);
}
