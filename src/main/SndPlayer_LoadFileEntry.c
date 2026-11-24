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

extern S *SndPlayer_ResetVolume(u32);
extern s32 FileEntry_GetSize(u32);
extern u32 Mem_AllocFromHeap(u32, u32, u32, u32);
extern void FileEntry_StartRead(u32, u32, s32);
extern void NNS_SndHandleInit(void *);

#pragma opt_strength_reduction off
S *SndPlayer_LoadFileEntry(u32 fileEntry, u32 slotIndex)
{
    S *player;
    s32 archiveSize;
    s32 reservedSlotOffset;
    player = SndPlayer_ResetVolume(slotIndex);
    player->slotIndex = slotIndex;
    player->loadFileEntry = fileEntry;
    archiveSize = FileEntry_GetSize(fileEntry);
    switch (slotIndex) {
    case 0:
    case 1:
    case 6:
    case 8:
        player->reservedSlotCount = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        player->reservedSlotCount = (archiveSize + 0x77ff) / 0x7800;
        break;
    case 7:
    case 9:
        player->reservedSlotCount = 1;
        break;
    }
    player->ownsArchiveData = 0;
    if (slotIndex == 6) {
        player->archiveData = Mem_AllocFromHeap(5, 0x41800, 1, 0);
        player->ownsArchiveData = 1;
    }
    if (slotIndex == 8) {
        player->archiveData = Mem_AllocFromHeap(5, 0x4b000, 1, 0);
        player->ownsArchiveData = 1;
    }
    FileEntry_StartRead(player->loadFileEntry, player->archiveData, archiveSize);
    NNS_SndHandleInit(player->sequenceHandle);
    reservedSlotOffset = 0;
    goto cond;
body:
    (player + reservedSlotOffset)->active = 1;
    reservedSlotOffset++;
cond:
    if (reservedSlotOffset < player->reservedSlotCount) goto body;
    return player;
}
