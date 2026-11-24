#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 sequenceHandle[4];
    u32 archiveData;
    u32 archiveCapacity;
    u32 loadFileEntry;
    u32 slotIndex;
    s32 volumeFx12;
    s32 appliedVolumeFx12;
    s32 fadeStepsRemaining;
    s32 fadeStartVolumeFx12;
    s32 fadeTargetVolumeFx12;
    s32 fadeStepCount;
    s32 reservedSlotCount : 4;
    u32 active : 1;
    u32 ownsArchiveData : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

extern s32 gSndSequencePlayerOwners[];
extern void NNS_SndPlayerStopSeqByPlayerNo(u32, u32);

void SndPlayer_StopOwnedSequences(S *player)
{
    s32 sequencePlayerIndex = 1;
    goto cond;
body:
    if (player->slotIndex == gSndSequencePlayerOwners[sequencePlayerIndex]) {
        NNS_SndPlayerStopSeqByPlayerNo(sequencePlayerIndex, 0);
        gSndSequencePlayerOwners[sequencePlayerIndex] = -1;
    }
    sequencePlayerIndex++;
cond:
    if (sequencePlayerIndex < 0x20) goto body;
}
