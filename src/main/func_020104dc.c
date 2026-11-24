#include "types.h"
typedef struct { u32 *f0; u32 f4; u8 pad8[0x114 - 8]; u32 f114; } S;
extern s32 PXI_IsCallbackReady(u32, u32);
extern s32 PXI_SendWordByFifo(u32, u32, u32);
extern void OS_SpinWait(u32);
extern void DC_FlushRange(void *, u32);
extern void DC_WaitWriteBufferEmpty(void);
extern void DC_InvalidateRange(void *, u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(u32);
BOOL func_020104dc(S *p, u32 a, s32 n) {
    u32 irq;
    u32 v;
    u32 *q;
    if ((((volatile S *)p)->f114 & 2) == 0) {
        p->f114 |= 2;
        if (PXI_IsCallbackReady(0xb, 1) == 0) {
            do {
                OS_SpinWait(100);
            } while (PXI_IsCallbackReady(0xb, 1) == 0);
        }
        func_020104dc(p, 0, 1);
    }
    DC_FlushRange(p->f0, 0x60);
    DC_WaitWriteBufferEmpty();
    for (;;) {
        p->f4 = a;
        p->f114 |= 0x20;
        while (PXI_SendWordByFifo(0xb, a, 1) < 0) {
        }
        if (a == 0) {
            q = p->f0;
            while (PXI_SendWordByFifo(0xb, (u32)q, 1) < 0) {
            }
        }
        irq = OS_DisableInterrupts();
        while ((p->f114 & 0x20) != 0) {
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(irq);
        DC_InvalidateRange(p->f0, 0x60);
        v = *p->f0;
        if (v != 4) break;
        if (--n <= 0) break;
    }
    return v == 0;
}
