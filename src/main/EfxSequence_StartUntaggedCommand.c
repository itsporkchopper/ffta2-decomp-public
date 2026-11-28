#include "types.h"

typedef struct {
    void *commandSlots[0x18];
    void *sequenceResource;
    s32 previousPositionWhole;
    s32 positionFx12;
    s8 attachmentPlaybackEnabled : 1;
    s8 completionCommandIssued : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    s8 nextAttachmentIndex;
    s8 commandSerialCounter;
} EfxUntaggedCommandSequencePrefixView;
extern EfxUntaggedCommandSequencePrefixView *gEfxCurrentSequenceContext;
extern void *Mem_AllocTailByCategory(s32, s32);
extern void EfxCommand_Init(void *, void *, s32, s32);
extern s32 EfxCommand_StartPlayback(void *, s32);
extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);

void EfxSequence_StartUntaggedCommand(EfxUntaggedCommandSequencePrefixView *sequence, void *commandResource, s32 attachmentContextIndex)
{
    s32 commandSlotIndex;
    gEfxCurrentSequenceContext = sequence;
    if (commandResource == 0) return;
    commandSlotIndex = 0;
    goto cond;
body:
    if (sequence->commandSlots[commandSlotIndex] == 0) {
        sequence->commandSlots[commandSlotIndex] = Mem_AllocTailByCategory(0x10, 0);
        if (attachmentContextIndex == -1) {
            if (sequence->attachmentPlaybackEnabled == 0) attachmentContextIndex = 0;
        }
        EfxCommand_Init(sequence->commandSlots[commandSlotIndex], commandResource, sequence->commandSerialCounter, attachmentContextIndex);
        ((u8 *)sequence->commandSlots[commandSlotIndex])[0xd] = 0;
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
