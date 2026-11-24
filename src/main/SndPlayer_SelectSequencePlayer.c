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

extern u8 *NNS_SndArcGetSeqArcParam(u32);
extern s32 gSndSequencePlayerOwners[];
extern s32 gSndSequencePlayerCursor;

s32 SndPlayer_SelectSequencePlayer(S *player)
{
    u8 *sequenceInfo = NNS_SndArcGetSeqArcParam(0);
    u32 defaultSequencePlayer;
    s32 playerCursor;
    if (sequenceInfo == 0) {
        return -1;
    }
    defaultSequencePlayer = sequenceInfo[5];
    if (defaultSequencePlayer >= 0x10) {
        gSndSequencePlayerOwners[defaultSequencePlayer] = player->slotIndex;
        return -1;
    }
    playerCursor = gSndSequencePlayerCursor + 1;
    playerCursor = playerCursor % 15;
    gSndSequencePlayerCursor = playerCursor;
    gSndSequencePlayerOwners[playerCursor + 1] = player->slotIndex;
    return playerCursor + 1;
}
