#include "efx_sequence_state.h"

extern void *Mem_AllocTailByCategory(s32, s32);

void Efx_AttachSequenceResource(s32 resourceIndex)
{
    s32 sequenceIndex;
    if (gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] == 0) return;
    sequenceIndex = 0;
    {
        EfxSequenceSlots *slots = gEfxCurrentSequenceSlots;
        goto cond;
body:
        if (slots->sequences[sequenceIndex] == 0) {
            gEfxCurrentSequenceSlots->sequences[sequenceIndex] = Mem_AllocTailByCategory(sizeof(EfxSequenceContext), 0);
            EfxSequence_Init(gEfxCurrentSequenceSlots->sequences[sequenceIndex], gEfxCurrentSequenceResourceTable->descriptors[resourceIndex]);
            return;
        }
        sequenceIndex++;
cond:
        if (sequenceIndex < 0x10) goto body;
    }
}
