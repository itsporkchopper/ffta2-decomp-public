#include "efx_sequence_state.h"

extern void Mem_FreeAny(void *);

void Efx_ClearSequenceContexts(void)
{
    s32 i = 0;
    goto cond;
body:
    if (gEfxCurrentSequenceSlots->sequences[i] != 0) {
        EfxSequence_ClearCommands(gEfxCurrentSequenceSlots->sequences[i]);
        Mem_FreeAny(gEfxCurrentSequenceSlots->sequences[i]);
        gEfxCurrentSequenceSlots->sequences[i] = 0;
    }
    i++;
cond:
    if (i < 0x10) goto body;
}
