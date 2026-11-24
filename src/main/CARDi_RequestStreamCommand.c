#include "types.h"
typedef struct { u32 *f0; u8 pad4[0x1c - 4]; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u32 f3c; u8 pad40[0x104 - 0x40]; u32 f104; u32 f108; u32 f10c; u32 f110; u32 f114; } G;
extern G gCardCommonAndThreadStack;
extern struct { u32 f0; u32 f4; } gOsThreadInfo;
extern void OSi_ReferSymbol(u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(u32 *);
extern void CARDi_SetTask(void *);
extern void CARDi_RequestStreamCommandCore(G *);
BOOL CARDi_RequestStreamCommand(u32 a, u32 b, u32 c, u32 d, u32 e, s32 f, u32 g2, u32 h, u32 i) {
    G *g = (G *)(u32)&gCardCommonAndThreadStack;
    u32 s;
    OSi_ReferSymbol(0x02000bc4);
    s = OS_DisableInterrupts();
    while (g->f114 & 4) {
        OS_SleepThread(&g->f10c);
    }
    g->f114 |= 4;
    g->f38 = d;
    g->f3c = e;
    OS_RestoreInterrupts(s);
    g->f1c = a;
    g->f20 = b;
    g->f24 = c;
    g->f2c = g2;
    g->f30 = h;
    g->f34 = i;
    if (f != 0) {
        CARDi_SetTask(CARDi_RequestStreamCommandCore);
        return 1;
    }
    gCardCommonAndThreadStack.f104 = gOsThreadInfo.f4;
    CARDi_RequestStreamCommandCore(g);
    return *g->f0 == 0;
}
