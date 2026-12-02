#include "efx_sequence_state.h"

extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);
extern void EfxNode_ReleaseExceptSerial(s32);

void EfxSequence_ReleaseCommandsExceptSerial(EfxSequenceContext *sequence, s32 serial)
{
    s32 i;
    if (sequence == 0) return;
    i = 0;
    goto cond;
body:
    if (sequence->commandSlots[i] != 0 && serial != sequence->commandSlots[i]->serial) {
        EfxCommand_NoopCleanup(sequence->commandSlots[i]);
        Mem_FreeAny(sequence->commandSlots[i]);
        sequence->commandSlots[i] = 0;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    EfxNode_ReleaseExceptSerial(serial);
}
