#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];

#pragma opt_propagation off
void func_0200645c(u32 a, u32 b)
{
    u32 old = OS_DisableInterrupts();
    u8 *base;
    if (a != 0) {
        ((u32 *)data_027e0000)[0xffe] &= ~b;
    }
    OS_RestoreInterrupts(old);
    base = data_027e0000;
    if (b & ((u32 *)base)[0xffe]) {
        return;
    }
    do {
        OS_SleepThread(data_027e0060);
    } while (!(b & ((u32 *)base)[0xffe]));
}
