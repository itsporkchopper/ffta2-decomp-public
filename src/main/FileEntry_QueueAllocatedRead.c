#include "types.h"

typedef struct { s32 fileEntryAddress; s32 packedReadScratchBuffer; } FileLoadRecord;

extern void FileEntry_PollFourLoadRecords(FileLoadRecord *);
extern s32 FileEntry_HasFreeSlot(void);
extern s32 FileEntry_Open(s32);
extern s32 FileEntry_GetSize(s32 entry);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_StartRead(s32, s32, s32);

#pragma opt_strength_reduction off
s32 FileEntry_QueueAllocatedRead(FileLoadRecord *loadRecords, s32 heapId, s32 pathAddress, s32 *byteCountOut)
{
    s32 loadRecordIndex;
    FileLoadRecord *loadRecord;
    s32 destinationAddress;
    s32 fileSizeBytes;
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
    loadRecord->fileEntryAddress = FileEntry_Open(pathAddress);
    fileSizeBytes = FileEntry_GetSize(loadRecord->fileEntryAddress);
    switch (heapId) {
    case 6:
        destinationAddress = Mem_AllocFromHeap(6, fileSizeBytes >= 0 ? fileSizeBytes : -fileSizeBytes, 5, 1);
        break;
    case 5:
        destinationAddress = Mem_AllocFromHeap(5, fileSizeBytes >= 0 ? fileSizeBytes : -fileSizeBytes, 5, 0);
        break;
    default:
        destinationAddress = Mem_AllocFromHeap(heapId, fileSizeBytes >= 0 ? fileSizeBytes : -fileSizeBytes, 5, 0);
        break;
    }
    FileEntry_StartRead(loadRecord->fileEntryAddress, destinationAddress, fileSizeBytes);
    if (byteCountOut != 0) *byteCountOut = fileSizeBytes;
    return destinationAddress;
}
#pragma opt_strength_reduction reset
