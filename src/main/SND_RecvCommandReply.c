#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
extern struct { N *f0; u32 f4; N *f8; N *fc; N *f10; s32 f14; u32 f18; u32 f1c; u32 f20; } gSndCommandState;
extern N *const gSndWaitingCommandLists[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SpinWait(u32);
extern u32 SNDi_GetFinishedCommandTag(void);
N *SND_RecvCommandReply(u32 flag) {
    u32 s;
    N *n;
    N *t;
    s32 idx;
    s32 nx;
    N **tb;
    s = OS_DisableInterrupts();
    if (flag & 1) {
        if (gSndCommandState.f4 == SNDi_GetFinishedCommandTag()) {
            do {
                OS_RestoreInterrupts(s);
                OS_SpinWait(100);
                s = OS_DisableInterrupts();
            } while (gSndCommandState.f4 == SNDi_GetFinishedCommandTag());
        }
    } else {
        if (gSndCommandState.f4 == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(s);
            return 0;
        }
    }
    idx = gSndCommandState.f14;
    n = gSndWaitingCommandLists[idx];
    nx = idx + 1;
    gSndCommandState.f14 = nx;
    if (nx > 8) gSndCommandState.f14 = 0;
    t = n;
    if (n->next != 0) {
        do {
            t = t->next;
        } while (t->next != 0);
    }
    if (gSndCommandState.f10 != 0) gSndCommandState.f10->next = n;
    else gSndCommandState.f0 = n;
    gSndCommandState.f10 = t;
    gSndCommandState.f1c = gSndCommandState.f1c - 1;
    gSndCommandState.f4 = gSndCommandState.f4 + 1;
    OS_RestoreInterrupts(s);
    return n;
}
