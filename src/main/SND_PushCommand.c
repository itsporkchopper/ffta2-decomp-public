#include "snd_command_state.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
void SND_PushCommand(SndCommandSlot *command) {
    u32 interruptState = OS_DisableInterrupts();
    SndCommandSlot *tail = gSndCommandState.pendingListTail;
    if (tail == 0) { gSndCommandState.pendingListHead = command; gSndCommandState.pendingListTail = command; } else { tail->next = command; gSndCommandState.pendingListTail = command; }
    command->next = 0;
    OS_RestoreInterrupts(interruptState);
}
