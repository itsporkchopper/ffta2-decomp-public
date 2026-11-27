#include "types.h"
typedef struct { u8 pad0[0x1c]; u32 f1c; u32 f20; u32 f24; u32 f28; u8 pad2c[0xc]; u32 f38; u32 f3c; u8 pad40[0x104 - 0x40]; void *f104; u8 pad108[0x10c - 0x108]; u8 o10c[8]; u32 f114; } G;
extern G gCardCommonAndThreadStack;
extern u8 gCardRomState[];
extern struct { u32 f0; } gCardRomBaseOffset;
extern u32 gOsThreadInfo[];
extern void CARD_CheckEnabled(void);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void MI_StopDma(u32);
extern BOOL CARDi_TryReadCardDma(void *);
extern void CARD_WaitRomAsync(void);
extern void CARDi_SetTask(void *);
extern void CARDi_ReadRomSyncCore(void *);
void CARDi_ReadRom(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    u8 *r4 = gCardRomState;
    G *p = &gCardCommonAndThreadStack;
    u32 irq;
    CARD_CheckEnabled();
    irq = OS_DisableInterrupts();
    goto cond;
body:
    OS_SleepThread(p->o10c);
cond:
    if ((((volatile G *)p)->f114 & 4) != 0) goto body;
    p->f114 |= 4;
    p->f38 = e;
    p->f3c = f;
    OS_RestoreInterrupts(irq);
    p->f28 = a;
    p->f20 = c;
    p->f1c = b + gCardRomBaseOffset.f0;
    p->f24 = d;
    if (a <= 3) {
        MI_StopDma(a);
    }
    if (CARDi_TryReadCardDma(r4) != 0) {
        if (g != 0) return;
        CARD_WaitRomAsync();
        return;
    }
    if (g != 0) {
        CARDi_SetTask((void *)CARDi_ReadRomSyncCore);
        return;
    }
    p->f104 = (void *)gOsThreadInfo[1];
    CARDi_ReadRomSyncCore(p);
}
