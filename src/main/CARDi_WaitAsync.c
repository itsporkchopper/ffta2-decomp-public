#include "types.h"
typedef struct { u32 *f0; u8 pad4[0x108 - 4]; u32 f108; u32 f10c; u32 f110; u32 f114; } G;
extern G gCardCommonAndThreadStack;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(u32 *);
BOOL CARDi_WaitAsync(void) {
    G *g = (G *)(u32)&gCardCommonAndThreadStack;
    u32 s = OS_DisableInterrupts();
    goto cond;
body:
    OS_SleepThread(&g->f10c);
cond:
    if (g->f114 & 4) goto body;
    OS_RestoreInterrupts(s);
    return *g->f0 == 0;
}
