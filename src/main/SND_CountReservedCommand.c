#include "snd_command_state.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
u32 SND_CountReservedCommand(void) {
    u32 count;
    u32 interruptState;
    SndCommandSlot *command;
    interruptState = OS_DisableInterrupts();
    count = 0;
    command = gSndCommandState.pendingListHead;
    while (command != 0) {
        command = command->next;
        count++;
    }
    OS_RestoreInterrupts(interruptState);
    return count;
}
