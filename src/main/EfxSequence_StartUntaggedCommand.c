#include "efx_sequence_state.h"

extern void *Mem_AllocTailByCategory(s32, s32);
extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);

void EfxSequence_StartUntaggedCommand(EfxSequenceContext *sequence, EfxCommandResource *commandResource, s32 attachmentContextIndex)
{
    s32 commandSlotIndex;
    gEfxCurrentSequenceContext = sequence;
    if (commandResource == 0) return;
    commandSlotIndex = 0;
    goto cond;
body:
    if (sequence->commandSlots[commandSlotIndex] == 0) {
        sequence->commandSlots[commandSlotIndex] = Mem_AllocTailByCategory(sizeof(EfxCommandContext), 0);
        if (attachmentContextIndex == -1) {
            if (sequence->attachmentPlaybackEnabled == 0) attachmentContextIndex = 0;
        }
        EfxCommand_Init(sequence->commandSlots[commandSlotIndex], commandResource, sequence->commandSerialCounter, attachmentContextIndex);
        sequence->commandSlots[commandSlotIndex]->sequenceSelectorTag = 0;
        if (EfxCommand_StartPlayback(sequence->commandSlots[commandSlotIndex], commandSlotIndex) == 0) {
            if (sequence->commandSlots[commandSlotIndex] != 0) {
                EfxCommand_NoopCleanup(sequence->commandSlots[commandSlotIndex]);
                Mem_FreeAny(sequence->commandSlots[commandSlotIndex]);
                sequence->commandSlots[commandSlotIndex] = 0;
            }
            sequence->commandSerialCounter++;
            return;
        }
        goto done;
    }
    commandSlotIndex++;
cond:
    if (commandSlotIndex < 0x18) goto body;
done:
    sequence->commandSerialCounter++;
}
