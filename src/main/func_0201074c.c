#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void func_0201065c(u32, u32, u32);
void func_0201074c(u32 a) {
    u16 *p = (u16 *)0x27ffc10;
    volatile u32 v;
    u32 irq;
    u32 *q;
    if (*p == 0) {
        q = (u32 *)((u8 *)p - 0x410);
    } else {
        q = (u32 *)((u8 *)p - 0x10);
    }
    v = *q;
    if (a == v) return;
    irq = OS_DisableInterrupts();
    func_0201065c(0xe, 0x11, 0);
    OS_RestoreInterrupts(irq);
}
