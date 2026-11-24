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

extern S *SndPlayer_LoadArchive(u32, u32);

#pragma opt_strength_reduction off
S *SndPlayer_LoadArchiveAuto(u32 archivePath)
{
    s32 freeSlotOffset = 0;
    goto cond;
body:
    if (gSndPlayers[freeSlotOffset + 2].active == 0) {
        goto out;
    }
    freeSlotOffset++;
cond:
    if (freeSlotOffset < 4) goto body;
out:
    return SndPlayer_LoadArchive(archivePath, freeSlotOffset + 2);
}
