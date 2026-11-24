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

extern u32 FileEntry_OpenPacked(u32, u32, u32, u32);
extern s32 FileEntry_GetSize(u32);
extern void FileEntry_Close(u32);
extern S *SndPlayer_LoadFileEntry(u32, u32);

S *SndPlayer_LoadPackedArchive(u32 archiveIndex, u32 archivePath, u32 entryId, u32 slotIndex)
{
    u32 fileEntry = FileEntry_OpenPacked(archiveIndex, archivePath, entryId, 1);
    if (FileEntry_GetSize(fileEntry) == 0) {
        FileEntry_Close(fileEntry);
        return 0;
    }
    return SndPlayer_LoadFileEntry(fileEntry, slotIndex);
}
