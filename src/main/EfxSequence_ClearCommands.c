#include "efx_sequence_state.h"

extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);

void EfxSequence_ClearCommands(EfxSequenceContext *sequence)
{
    s32 i;
    EfxCommandContext *command;
    EfxSequence_NoopCommandCleanup();
    i = 0;
    goto cond;
body:
    command = sequence->commandSlots[i];
    if (command != 0) {
        EfxCommand_NoopCleanup(command);
        Mem_FreeAny(command);
        sequence->commandSlots[i] = 0;
    }
    i++;
cond:
    if (i < 0x18) goto body;
}
