#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; } P;
typedef struct { P *f0; u8 pad4[0x38 - 4]; void (*f38)(u32); u32 f3c; u32 f40; u32 o44[0x30]; u32 f104; u32 f108; u32 f10c; u32 f110; u32 f114; u8 pad118[8]; u32 f120; } G;
extern G gCardCommonAndThreadStack;
extern struct { u32 f0; u32 f4; } gOsThreadInfo;
extern void OSi_ReferSymbol(u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_Terminate(void);
extern void OS_SleepThread(u32 *);
extern void OS_WakeupThread(u32 *);
extern void OS_WakeupThreadDirect(u32 *);
extern void CARD_CheckEnabled(void);
extern void CARDi_IdentifyBackupCore(u32);
extern s32 CARDi_Request(G *, u32, u32);
BOOL CARD_IdentifyBackup(u32 a) {
    G *g = (G *)(u32)&gCardCommonAndThreadStack;
    u32 s;
    u32 s2;
    u32 arg;
    void (*cb)(u32);
    OSi_ReferSymbol(0x02000bc4);
    if (a == 0) {
        OS_Terminate();
    }
    CARD_CheckEnabled();
    s = OS_DisableInterrupts();
    while (g->f114 & 4) {
        OS_SleepThread(&g->f10c);
    }
    g->f114 |= 4;
    g->f38 = 0;
    g->f3c = 0;
    OS_RestoreInterrupts(s);
    CARDi_IdentifyBackupCore(a);
    gCardCommonAndThreadStack.f104 = gOsThreadInfo.f4;
    CARDi_Request(g, 2, 1);
    g->f0->fc = 0;
    g->f0->f10 = (u32)&g->f120;
    g->f0->f14 = 1;
    CARDi_Request(g, 6, 1);
    cb = g->f38;
    arg = g->f3c;
    s2 = OS_DisableInterrupts();
    g->f114 &= ~0x4c;
    OS_WakeupThread(&g->f10c);
    if (g->f114 & 0x10) {
        OS_WakeupThreadDirect(g->o44);
    }
    OS_RestoreInterrupts(s2);
    if (cb != 0) {
        cb(arg);
    }
    return g->f0->f0 == 0;
}
