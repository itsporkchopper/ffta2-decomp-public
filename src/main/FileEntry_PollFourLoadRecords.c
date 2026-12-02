#include "types.h"

typedef struct { s32 fileEntryAddress; void *packedReadScratchBuffer; } FileLoadRecord;

extern s32 FileEntry_IsDone(s32);
extern void FileEntry_Close(s32);
extern void Mem_Free(void *);

static inline void fr(void *p)
{
    if (p != 0) {
        Mem_Free(p);
    }
}

#pragma opt_strength_reduction off
s32 FileEntry_PollFourLoadRecords(FileLoadRecord *loadRecords)
{
    s32 loadRecordIndex, pendingReadCount;
    FileLoadRecord *loadRecord;
    pendingReadCount = 0;
    loadRecordIndex = 0;
    goto cond;
body:
    loadRecord = &loadRecords[loadRecordIndex];
    if (loadRecords[loadRecordIndex].fileEntryAddress == 0) goto next;
    if (FileEntry_IsDone(loadRecords[loadRecordIndex].fileEntryAddress) != 1) {
        pendingReadCount++;
        goto next;
    }
    FileEntry_Close(loadRecord->fileEntryAddress);
    loadRecord->fileEntryAddress = 0;
    if (loadRecord->packedReadScratchBuffer != 0) {
        fr(loadRecord->packedReadScratchBuffer);
        loadRecord->packedReadScratchBuffer = 0;
    }
next:
    loadRecordIndex++;
cond:
    if (loadRecordIndex < 4) goto body;
    return pendingReadCount;
}
#pragma opt_strength_reduction reset
