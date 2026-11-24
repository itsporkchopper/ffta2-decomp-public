#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
void MI_StopDma(u32 ch) {
    u32 irq = OS_DisableInterrupts();
    vu16 *c = (vu16 *)(0x40000b0 + (ch * 6 + 5) * 2);
    *c &= ~0x3a00;
    *c &= ~0x8000;
    *c;
    *c;
    if (ch == 0) {
        vu32 *r = (vu32 *)(0x40000b0 + ch * 12);
        r[0] = 0;
        r[1] = 0;
        r[2] = 0x81400001;
    }
    OS_RestoreInterrupts(irq);
}
