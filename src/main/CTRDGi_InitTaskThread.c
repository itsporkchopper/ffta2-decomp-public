#include "types.h"
typedef struct { u8 pad0[0xc0]; u32 fc0; } S;
extern S *gCtrdgTaskWorkPointer;
extern u8 gCtrdgTaskInfo[];
extern u8 gMslErrno[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void CTRDGi_InitTaskInfo(void *);
extern void CTRDGi_TaskThread(void);
extern void OS_CreateThread(void *, void *, void *, void *, u32, u32);
extern void OS_WakeupThreadDirect(void *);
void CTRDGi_InitTaskThread(S *a) {
    u32 irq = OS_DisableInterrupts();
    if (gCtrdgTaskWorkPointer == 0) {
        gCtrdgTaskWorkPointer = a;
        CTRDGi_InitTaskInfo((u8 *)a + 0xc4);
        CTRDGi_InitTaskInfo(gCtrdgTaskInfo);
        a->fc0 = 0;
        OS_CreateThread(a, (void *)CTRDGi_TaskThread, a, gMslErrno, 0x400, 0x14);
        OS_WakeupThreadDirect(a);
    }
    OS_RestoreInterrupts(irq);
}
