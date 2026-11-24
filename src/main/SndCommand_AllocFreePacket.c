#include "types.h"
typedef struct N { struct N *next; } N;
extern struct { N *f0; u32 f4; N *f8; N *fc; N *f10; } gSndCommandState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
N *SndCommand_AllocFreePacket(void) {
    u32 s = OS_DisableInterrupts();
    N *h = gSndCommandState.f0;
    N *nx;
    if (h == 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    nx = h->next;
    gSndCommandState.f0 = nx;
    if (nx == 0) gSndCommandState.f10 = 0;
    OS_RestoreInterrupts(s);
    return h;
}
