#include "types.h"
typedef struct { u32 *f0; u8 pad4[4]; s32 f8; s32 fc; u32 f10[2]; s32 f18; } G;
extern G gCardCommonAndThreadStack;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_Terminate(void);
extern void OS_WakeupThread(u32 *);
void CARDi_UnlockResource(s32 a, s32 b) {
    G *g = (G *)(u32)&gCardCommonAndThreadStack;
    u32 s = OS_DisableInterrupts();
    if (g->f8 != a || g->fc == 0) {
        OS_Terminate();
    } else {
        if (g->f18 != b) {
            OS_Terminate();
        }
        if (--g->fc == 0) {
            g->f8 = -3;
            g->f18 = 0;
            OS_WakeupThread(g->f10);
        }
    }
    *g->f0 = 0;
    OS_RestoreInterrupts(s);
}
