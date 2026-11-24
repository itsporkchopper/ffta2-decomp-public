#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
typedef struct { u32 a : 5; u32 c : 1; u32 b : 26; } W;
s32 PXI_SendWordByFifo(u32 a, u32 b, u32 c) {
    W w;
    vu16 *cnt = (vu16 *)0x4000184;
    u32 irq;
    w.a = a;
    w.c = c;
    w.b = b;
    if (*cnt & 0x4000) {
        *cnt |= 0xc000;
        return -1;
    }
    irq = OS_DisableInterrupts();
    if (*cnt & 2) {
        OS_RestoreInterrupts(irq);
        return -2;
    }
    *(u32 *)0x4000188 = *(u32 *)&w;
    OS_RestoreInterrupts(irq);
    return 0;
}
