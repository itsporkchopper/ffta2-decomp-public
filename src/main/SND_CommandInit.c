#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
extern N gSndCommandPool[];
typedef struct { N *f0; u32 f4; N *f8; N *fc; N *f10; u32 f14; u32 f18; u32 f1c; u32 f20; } G;
extern G gSndCommandState;
extern struct { u8 pad[0xac8]; u32 v; } gSndCommandPoolEntry140;
extern u8 gSndLastCommand[];
extern u8 gSndSharedWorkBuffer[];
extern u8 *gSndSharedWork;
extern void SndCommand_InitPxi(void);
extern void SNDi_InitSharedWork(void *);
extern u32 *SND_AllocCommand(u32);
extern void SND_PushCommand(u32 *);
extern void SND_FlushCommand(u32);
#pragma opt_strength_reduction off
void SND_CommandInit(void) {
    s32 i;
    u32 *p;
    SndCommand_InitPxi();
    gSndCommandState.f0 = gSndCommandPool;
    i = 0;
    goto cond;
body:
    gSndCommandPool[i].next = &gSndCommandPool[i + 1];
    i++;
cond:
    if (i < 0xff) goto body;
    gSndCommandPoolEntry140.v = 0;
    gSndCommandState.f10 = (N *)gSndLastCommand;
    gSndCommandState.f8 = 0;
    gSndCommandState.fc = 0;
    gSndCommandState.f1c = 0;
    gSndCommandState.f14 = 0;
    gSndCommandState.f18 = 0;
    gSndCommandState.f20 = 1;
    gSndCommandState.f4 = 0;
    gSndSharedWork = gSndSharedWorkBuffer;
    SNDi_InitSharedWork(gSndSharedWorkBuffer);
    p = SND_AllocCommand(1);
    if (p == 0) return;
    p[1] = 0x1d;
    p[2] = (u32)gSndSharedWork;
    SND_PushCommand(p);
    SND_FlushCommand(1);
}
