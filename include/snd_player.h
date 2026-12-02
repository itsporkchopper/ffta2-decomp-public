#ifndef FFTA2_SND_PLAYER_H
#define FFTA2_SND_PLAYER_H

#include "file_entry_slot.h"

typedef struct {
    u8 archiveState[0x94];
    u8 *sequenceHandle;
    u8 *archiveData;
    u32 archiveCapacity;
    FileEntrySlot *loadFileEntry;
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
    u32 preferDirectSequence : 1;
} SndPlayer;

SndPlayer *SndPlayer_LoadArchiveAuto(u32 archivePath);
s32 SndPlayer_FinishArchiveLoad(SndPlayer *player);
void SndPlayer_Start(SndPlayer *player, u32 sequenceId);
void SndPlayer_FadeVolume(SndPlayer *player, s32 fadeStepCount, s32 volumePercent);
void SndPlayer_UnloadArchive(SndPlayer *player);
void SndPlayer_Stop(SndPlayer *player);

#endif
