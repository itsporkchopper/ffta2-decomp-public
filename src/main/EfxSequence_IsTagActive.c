#include "efx_sequence_state.h"

extern s32 EfxNode_HasSequenceTag(s32);

s32 EfxSequence_IsTagActive(EfxSequenceContext *sequence, s32 sequenceSelectorTag)
{
    s32 i;
    if (sequence == 0) return 0;
    i = 0;
    goto cond;
body:
    {
        EfxCommandContext *command = sequence->commandSlots[i];
        if (command != 0 && command->sequenceSelectorTag == sequenceSelectorTag) return 1;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return EfxNode_HasSequenceTag(sequenceSelectorTag);
}
