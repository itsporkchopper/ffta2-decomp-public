#include "types.h"

extern struct { u32 pad0; u32 n; } gOsThreadState;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

u32 OS_EnableScheduler(void)
{
    u32 s = OS_DisableInterrupts();
    u32 old = 0;
    u32 n;

    n = gOsThreadState.n;
    if (n != 0) {
        gOsThreadState.n = n - 1;
        old = n;
    }
    OS_RestoreInterrupts(s);
    return old;
}
