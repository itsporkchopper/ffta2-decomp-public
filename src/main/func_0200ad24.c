#include "types.h"
extern void (*FifoRecvCallbackTable[])(u32, u32, u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
typedef struct { u32 a : 5; u32 c : 1; u32 b : 26; } W;
void func_0200ad24(void) {
    W w;
    vu16 *cnt = (vu16 *)0x4000184;
    for (;;) {
        s32 r;
        u32 irq;
        if (*cnt & 0x4000) {
            *cnt |= 0xc000;
            r = -3;
        } else {
            irq = OS_DisableInterrupts();
            if (*cnt & 0x100) {
                OS_RestoreInterrupts(irq);
                r = -4;
            } else {
                *(u32 *)&w = *(vu32 *)0x4100000;
                OS_RestoreInterrupts(irq);
                r = 0;
            }
        }
        if (r == -4) return;
        if (r == -3) continue;
        if (w.a == 0) continue;
        if (FifoRecvCallbackTable[w.a] != 0) {
            FifoRecvCallbackTable[w.a](w.a, w.b, w.c);
            continue;
        }
        if (w.c != 0) continue;
        w.c = 1;
        if (*cnt & 0x4000) {
            *cnt |= 0xc000;
        } else {
            irq = OS_DisableInterrupts();
            if (*cnt & 2) {
                OS_RestoreInterrupts(irq);
            } else {
                *(u32 *)(cnt + 2) = *(u32 *)&w;
                OS_RestoreInterrupts(irq);
            }
        }
    }
}
