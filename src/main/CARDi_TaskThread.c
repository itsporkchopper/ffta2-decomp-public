#include "types.h"
typedef struct G G;
struct G { u8 pad0[0x40]; void (*f40)(G *); u8 pad44[0x114 - 0x44]; u32 f114; };
extern G gCardCommonAndThreadStack;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(u32);
void CARDi_TaskThread(void) {
    G *g = &gCardCommonAndThreadStack;
    u32 irq;
    for (;;) {
        irq = OS_DisableInterrupts();
        while ((g->f114 & 8) == 0) {
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(irq);
        g->f40(g);
    }
}
