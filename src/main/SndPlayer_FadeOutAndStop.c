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
} SndPlayerView;

extern SndPlayerView gSndPlayers[];

extern void NNS_SndPlayerStopSeq(void *, s32);

void SndPlayer_FadeOutAndStop(SndPlayerView *player, s32 fadeStepCount)
{
    player->volumeFx12 = 0;
    player->fadeStepsRemaining = 0;
    player->appliedVolumeFx12 = 0;
    NNS_SndPlayerStopSeq(player->sequenceHandle, fadeStepCount);
}
