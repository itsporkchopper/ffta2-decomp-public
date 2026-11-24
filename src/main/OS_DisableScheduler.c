#include "types.h"

extern struct { u32 pad0; u32 n; } gOsThreadState;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

u32 OS_DisableScheduler(void)
{
    u32 s = OS_DisableInterrupts();
    u32 old;
    u32 n;

    n = gOsThreadState.n;
    if (n < 0xffffffff) {
        old = n;
        gOsThreadState.n = n + 1;
    }
    OS_RestoreInterrupts(s);
    return old;
}
