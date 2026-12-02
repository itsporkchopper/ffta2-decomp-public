#include "efx_sequence_state.h"

extern void *Mem_AllocTailByCategory(s32, s32);
extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);

s32 EfxSequence_StartCommand(EfxSequenceContext *sequence, EfxCommandResource *resource,
    u8 sequenceSelectorTag, u8 attachmentTileX, u8 attachmentTileY)
{
    s32 commandSlotIndex;
    gEfxCurrentSequenceContext = sequence;
    if (resource == 0) return 0;
    commandSlotIndex = 0;
    goto cond;
body:
    if (sequence->commandSlots[commandSlotIndex] == 0) {
        sequence->commandSlots[commandSlotIndex] = Mem_AllocTailByCategory(sizeof(EfxCommandContext), 0);
        EfxCommand_Init(sequence->commandSlots[commandSlotIndex], resource, sequence->commandSerialCounter, -1);
        sequence->commandSlots[commandSlotIndex]->sequenceSelectorTag = sequenceSelectorTag;
        sequence->commandSlots[commandSlotIndex]->attachmentTileX = attachmentTileX;
        sequence->commandSlots[commandSlotIndex]->attachmentTileY = attachmentTileY;
        if (EfxCommand_StartPlayback(sequence->commandSlots[commandSlotIndex], commandSlotIndex) == 0) {
            if (sequence->commandSlots[commandSlotIndex] != 0) {
                EfxCommand_NoopCleanup(sequence->commandSlots[commandSlotIndex]);
                Mem_FreeAny(sequence->commandSlots[commandSlotIndex]);
                sequence->commandSlots[commandSlotIndex] = 0;
            }
            sequence->commandSerialCounter++;
            return 0;
        }
        goto done;
    }
    commandSlotIndex++;
cond:
    if (commandSlotIndex < 0x18) goto body;
done:
    sequence->commandSerialCounter++;
    /* After a full scan, the next word points to the sequence descriptor. */
#ifdef __MWERKS__
    return (*(EfxCommandContext **)((u8 *)sequence + commandSlotIndex * sizeof(sequence->commandSlots[0])))->serial;
#else
    if (commandSlotIndex == 0x18) {
        const u8 *indices = sequence->descriptor->header.timedCommandIndices;
        u32 halfword = indices[2] | (u32)indices[3] << 8;
        return (s32)(halfword ^ 0x8000u) - 0x8000;
    }
    return sequence->commandSlots[commandSlotIndex]->serial;
#endif
}
