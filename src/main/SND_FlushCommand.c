#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
typedef struct { N *f0; u32 f4; N *f8; N *fc; N *f10; u32 f14; s32 f18; s32 f1c; u32 f20; } G;
extern G gSndCommandState;
extern N *gSndWaitingCommandLists[];
extern u8 gSndCommandPool[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern u32 SND_RecvCommandReply(u32);
extern void DC_FlushRange(void *, u32);
extern s32 PXI_SendWordByFifo(u32, N *, u32);
extern void SndCommand_RequestProcessing(void);
u32 SND_FlushCommand(u32 flags) {
    u32 s;
    s = OS_DisableInterrupts();
    if (gSndCommandState.f8 == 0) {
        OS_RestoreInterrupts(s);
        return 1;
    }
    if (gSndCommandState.f1c >= 8) {
        if ((flags & 1) == 0) {
            OS_RestoreInterrupts(s);
            return 0;
        }
        do {
            SND_RecvCommandReply(1);
        } while (gSndCommandState.f1c >= 8);
        if (gSndCommandState.f8 == 0) {
            OS_RestoreInterrupts(s);
            return 1;
        }
    }
    DC_FlushRange(gSndCommandPool, 0x1800);
    if (PXI_SendWordByFifo(7, gSndCommandState.f8, 0) < 0) {
        if ((flags & 1) == 0) {
            OS_RestoreInterrupts(s);
            return 0;
        }
        goto cond;
    body:
        OS_RestoreInterrupts(s);
        SND_RecvCommandReply(0);
        s = OS_DisableInterrupts();
        DC_FlushRange(gSndCommandPool, 0x1800);
        if (gSndCommandState.f8 == 0) {
            OS_RestoreInterrupts(s);
            return 1;
        }
    cond:
        if (gSndCommandState.f1c >= 8) goto body;
        if (PXI_SendWordByFifo(7, gSndCommandState.f8, 0) < 0) goto body;
    }
    gSndWaitingCommandLists[gSndCommandState.f18] = gSndCommandState.f8;
    gSndCommandState.f18 = gSndCommandState.f18 + 1;
    if (gSndCommandState.f18 > 8) gSndCommandState.f18 = 0;
    gSndCommandState.f8 = 0;
    gSndCommandState.fc = 0;
    gSndCommandState.f1c = gSndCommandState.f1c + 1;
    gSndCommandState.f20 = gSndCommandState.f20 + 1;
    OS_RestoreInterrupts(s);
    if (flags & 2) SndCommand_RequestProcessing();
    return 1;
}
