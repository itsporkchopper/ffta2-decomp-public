#include "snd_command_state.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
SndCommandSlot *SndCommand_AllocFreePacket(void) {
    u32 s = OS_DisableInterrupts();
    SndCommandSlot *h = gSndCommandState.freeListHead;
    SndCommandSlot *nx;
    if (h == 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    nx = h->next;
    gSndCommandState.freeListHead = nx;
    if (nx == 0) gSndCommandState.freeListTail = 0;
    OS_RestoreInterrupts(s);
    return h;
}
