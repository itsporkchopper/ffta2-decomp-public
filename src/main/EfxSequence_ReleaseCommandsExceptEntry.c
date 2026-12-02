#include "efx_sequence_state.h"

extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);
extern void EfxNode_ReleaseExceptSerial(s32);

void EfxSequence_ReleaseCommandsExceptEntry(EfxSequenceContext *sequence, EfxCommandContext *retainedCommand)
{
    s32 i;
    if (sequence == 0 || retainedCommand == 0) return;
    i = 0;
    goto cond;
body:
    if (sequence->commandSlots[i] != 0 && sequence->commandSlots[i] != retainedCommand) {
        EfxCommand_NoopCleanup(sequence->commandSlots[i]);
        Mem_FreeAny(sequence->commandSlots[i]);
        sequence->commandSlots[i] = 0;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    EfxNode_ReleaseExceptSerial(retainedCommand->serial);
}
