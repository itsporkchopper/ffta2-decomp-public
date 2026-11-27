#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern u8 gOsIrqHandlerTable[];
extern u8 gOsIrqWaitQueue[];

#pragma opt_propagation off
void OS_WaitIrq(u32 a, u32 b)
{
    u32 old = OS_DisableInterrupts();
    u8 *base;
    if (a != 0) {
        ((u32 *)gOsIrqHandlerTable)[0xffe] &= ~b;
    }
    OS_RestoreInterrupts(old);
    base = gOsIrqHandlerTable;
    if (b & ((u32 *)base)[0xffe]) {
        return;
    }
    do {
        OS_SleepThread(gOsIrqWaitQueue);
    } while (!(b & ((u32 *)base)[0xffe]));
}
