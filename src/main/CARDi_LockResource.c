#include "types.h"
typedef struct { u32 *f0; u8 pad4[4]; s32 f8; s32 fc; u32 f10[2]; s32 f18; } G;
extern G gCardCommonAndThreadStack;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_Terminate(void);
extern void OS_SleepThread(u32 *);
void CARDi_LockResource(s32 a, s32 b) {
    G *g = (G *)(u32)&gCardCommonAndThreadStack;
    u32 s = OS_DisableInterrupts();
    if (g->f8 == a) {
        if (g->f18 != b) {
            OS_Terminate();
        }
    } else {
        goto cond;
    body:
        OS_SleepThread(g->f10);
    cond:
        if (g->f8 != -3) goto body;
        g->f8 = a;
        g->f18 = b;
    }
    g->fc++;
    *g->f0 = 0;
    OS_RestoreInterrupts(s);
}
