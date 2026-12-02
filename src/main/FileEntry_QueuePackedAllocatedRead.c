#include "types.h"

typedef struct { s32 fileEntryAddress; s32 packedReadScratchBuffer; } FileLoadRecord;

extern void FileEntry_PollFourLoadRecords(FileLoadRecord *);
extern s32 FileEntry_HasFreeSlot(void);
extern s32 FileEntry_OpenPacked(s32, s32, s32, s32);
extern s32 FileEntry_GetPackedReadScratchSize(s32);
extern void FileEntry_SetPackedReadScratchBuffer(s32, s32);
extern s32 FileEntry_GetSize(s32);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_StartRead(s32, s32, s32);

#pragma opt_strength_reduction off
s32 FileEntry_QueuePackedAllocatedRead(FileLoadRecord *loadRecords, s32 kind, s32 packedIndexAddress, s32 y, s32 entryIndex, s32 *byteCountOut)
{
    s32 loadRecordIndex, packedReadScratchSize;
    FileLoadRecord *loadRecord;

    FileEntry_PollFourLoadRecords(loadRecords);
    if (FileEntry_HasFreeSlot() < 1) return 0;
    loadRecordIndex = 0;
    goto cond;
body:
    loadRecord = &loadRecords[loadRecordIndex];
    if (loadRecords[loadRecordIndex].fileEntryAddress == 0) goto found;
    loadRecordIndex++;
cond:
    if (loadRecordIndex < 4) goto body;
found:
    if (loadRecordIndex == 4) return 0;
    loadRecord->packedReadScratchBuffer = 0;
    loadRecord->fileEntryAddress = FileEntry_OpenPacked(packedIndexAddress, y, entryIndex, 1);
    packedReadScratchSize = FileEntry_GetPackedReadScratchSize(packedIndexAddress);
    if (packedReadScratchSize != 0) {
        loadRecord->packedReadScratchBuffer = Mem_AllocFromHeap(6, packedReadScratchSize >= 0 ? packedReadScratchSize : -packedReadScratchSize, 5, 1);
        FileEntry_SetPackedReadScratchBuffer(loadRecord->fileEntryAddress, loadRecord->packedReadScratchBuffer);
    }
    y = FileEntry_GetSize(loadRecord->fileEntryAddress);
    switch (kind) {
    case 6:
        kind = Mem_AllocFromHeap(6, y >= 0 ? y : -y, 5, 1);
        break;
    case 5:
        kind = Mem_AllocFromHeap(5, y >= 0 ? y : -y, 5, 0);
        break;
    default:
        kind = Mem_AllocFromHeap(kind, y >= 0 ? y : -y, 5, 0);
        break;
    }
    FileEntry_StartRead(loadRecord->fileEntryAddress, kind, y);
    if (byteCountOut != 0) *byteCountOut = y;
    return kind;
}
#pragma opt_strength_reduction reset
