#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
void MI_WaitDma(u32 ch) {
    u32 irq = OS_DisableInterrupts();
    vu32 *ctl = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*ctl & 0x80000000) {}
    if (ch == 0) {
        vu32 *r = (vu32 *)(0x40000b0 + ch * 12);
        r[0] = 0;
        r[1] = 0;
        r[2] = 0x81400001;
    }
    OS_RestoreInterrupts(irq);
}
