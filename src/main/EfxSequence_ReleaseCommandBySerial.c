#include "efx_sequence_state.h"

extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);
extern void EfxNode_ReleaseBySerial(s32);

void EfxSequence_ReleaseCommandBySerial(EfxSequenceContext *sequence, s32 serial)
{
    s32 i;
    if (sequence == 0) return;
    i = 0;
    goto cond;
body:
    if (sequence->commandSlots[i] != 0 && serial == sequence->commandSlots[i]->serial) {
        EfxCommand_NoopCleanup(sequence->commandSlots[i]);
        Mem_FreeAny(sequence->commandSlots[i]);
        sequence->commandSlots[i] = 0;
        goto out;
    }
    i++;
cond:
    if (i < 0x18) goto body;
out:
    EfxNode_ReleaseBySerial(serial);
}
