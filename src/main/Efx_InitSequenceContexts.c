#include "efx_sequence_state.h"

void Efx_InitSequenceContexts(void)
{
    s32 i = 0;
    goto cond;
body:
    gEfxCurrentSequenceSlots->sequences[i] = 0;
    i++;
cond:
    if (i < 0x10) goto body;
    gEfxCurrentSequenceSlots->wholeUpdateAccumulator = 0;
    gEfxCurrentSequenceSlots->updateAccumulatorFx12 = 0;
}
