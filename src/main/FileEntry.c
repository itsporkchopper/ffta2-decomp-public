#include "file_entry_slot.h"

typedef struct OsThreadRecord OsThreadRecord;
struct OsThreadRecord {
    u32 context[0x64 / sizeof(u32)];
    u32 state;
    OsThreadRecord *next;
    u32 id;
    u32 priority;
    u32 profiler;
    void *waitQueue;
    OsThreadRecord *waitPrevious;
    OsThreadRecord *waitNext;
    void *mutex;
    void *mutexQueueHead;
    void *mutexQueueTail;
    u32 stackLow;
    u32 stackHigh;
    u32 stackWarningOffset;
    void *joinQueueHead;
    void *joinQueueTail;
    void *specific[3];
    void *alarmForSleep;
    void (*destructor)(void *);
    void *userParameter;
    s32 systemErrno;
};

typedef char OsThreadRecordSize[(sizeof(OsThreadRecord) == 0xc0) ? 1 : -1];

typedef struct {
    u32 header[9];
    s32 start;
    s32 end;
    s32 position;
    u32 commandStorage[6];
} FileEntryFsFile;

typedef struct {
    s8 readState;
    u8 reserved[3];
    u32 pathHashSize;
} FileEntryReadThreadState;

extern FileEntryFsFile gFileEntryArchiveFile;
extern FileEntryFsFile gFileEntryBlockingFile;
extern FileEntryReadThreadState gFileEntryReadThreadStateAndPathHashSize;
extern u32 gFileEntryReadThreadLockIdStorage;
extern u8 gFileEntryBackupActivityMarkerAnchor;
extern u8 gFileEntryQueue[];

extern const u8 gFileEntryPcIndexSizePath[];
extern const u8 gFileEntryPcIndexReadPath[];
extern const u8 gFileEntryEffectTableSizePath[];
extern const u8 gFileEntryEffectTableReadPath[];
extern const u8 gFileEntryPcArchiveOpenPath[];

extern void FS_InitFile(FileEntryFsFile *);
extern BOOL FS_OpenFile(u32 fileAddress, u32 pathAddress);
extern s32 FS_ReadFile(u32 fileAddress, u32 destinationAddress, u32 byteCount);
extern BOOL FS_CloseFile(FileEntryFsFile *);
extern BOOL FS_SeekFile(FileEntryFsFile *, s32, s32);
extern u32 OS_GetLockID(void);
extern void OS_CreateThread(OsThreadRecord *, void (*)(void), u32, u8 *, u32, u32);
extern void Thread_YieldToThread(OsThreadRecord *);
extern void OS_WakeupThreadDirect(OsThreadRecord *);
extern void AudioStream_YieldToThread(void);
extern void CallbackQueue_YieldToWorkers(void);
extern void CallbackQueue_WaitForVBlanks(u32);
extern void MI_UncompressLZ8(u32, u32);
extern void MI_UncompressRL8(u32, u32);
extern void MI_UncompressHuffman(u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 strlen(const char *);
extern u32 FileEntry_HashPath(char *, u32);
extern u32 Mem_AllocFromHeap(u32, s32, u32, s32);

void FileEntry_LoadIndicesAndResetSlots(void);
s32 FileEntry_GetFileSizeByPath(u32 pathAddress);
void FileEntry_ReadFileBlocking(u32 pathAddress, u32 destinationAddress, u32 byteCount);
void FileEntry_ReadThreadMain(void);
u32 FileEntry_GetSize(FileEntrySlot *entry);
void FileEntry_StartRead(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount);
u32 FileEntry_IsDone(FileEntrySlot *entry);

s32 gFileEntryReadChunkSize = 0x800;

u32 gFileEntryReadThreadEnabled;
OsThreadRecord gFileEntryReadThread;
u32 gFileEntryReadThreadStack[0x800 / sizeof(u32)];
/* The collision walk also reads the stored pointer as an ARM word. */
union {
    u8 *bytes;
    u32 address;
} gFileEntryPackedPathIndexBuffer;
u8 *gFileEntryEffectTableBuffer;
FileEntrySlot gFileEntries[FILE_ENTRY_SLOT_COUNT];

void FileEntry_Initialize(void)
{
    FS_InitFile(&gFileEntryBlockingFile);
    FS_InitFile(&gFileEntryArchiveFile);
    gFileEntryReadThreadStateAndPathHashSize.readState = 0;
    FileEntry_LoadIndicesAndResetSlots();
    gFileEntryReadThreadLockIdStorage = OS_GetLockID();
    OS_CreateThread(&gFileEntryReadThread, FileEntry_ReadThreadMain, 0, (u8 *)(gFileEntryReadThreadStack + 0x800 / sizeof(u32)), 0x800, 0x12);
    gFileEntryReadThreadEnabled = 1;
}

void FileEntry_YieldToReadThread(void)
{
    if (gFileEntryReadThreadEnabled == 0) {
        return;
    }
    Thread_YieldToThread(&gFileEntryReadThread);
}

void FileEntry_WakeReadThread(void)
{
    if (gFileEntryReadThreadEnabled == 0) {
        return;
    }
    OS_WakeupThreadDirect(&gFileEntryReadThread);
}

void FileEntry_SetBackupActivityMarker(u8 backupActivityMarker)
{
    gFileEntryBackupActivityMarkerAnchor = backupActivityMarker;
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_propagation off



void FileEntry_LoadIndicesAndResetSlots(void)
{
    s32 fileSizeBytes;
    s32 resetIndex;
    s32 fromFront;
    s32 allocationSizeBytes;
    gFileEntryBackupActivityMarkerAnchor = 0;
    fileSizeBytes = FileEntry_GetFileSizeByPath((u32)gFileEntryPcIndexSizePath);
    allocationSizeBytes = fileSizeBytes;
    fromFront = fileSizeBytes < 0 ? 0 : (allocationSizeBytes = fileSizeBytes, 1);
    if (allocationSizeBytes < 0) allocationSizeBytes = -allocationSizeBytes;
    gFileEntryPackedPathIndexBuffer.bytes = (u8 *)Mem_AllocFromHeap(0, allocationSizeBytes, 1, fromFront);
    FileEntry_ReadFileBlocking((u32)gFileEntryPcIndexReadPath, (u32)gFileEntryPackedPathIndexBuffer.bytes, fileSizeBytes);
    fileSizeBytes = FileEntry_GetFileSizeByPath((u32)gFileEntryEffectTableSizePath);
    allocationSizeBytes = fileSizeBytes;
    fromFront = fileSizeBytes < 0 ? 0 : (allocationSizeBytes = fileSizeBytes, 1);
    if (allocationSizeBytes < 0) allocationSizeBytes = -allocationSizeBytes;
    gFileEntryEffectTableBuffer = (u8 *)Mem_AllocFromHeap(0, allocationSizeBytes, 1, fromFront);
    FileEntry_ReadFileBlocking((u32)gFileEntryEffectTableReadPath, (u32)gFileEntryEffectTableBuffer, fileSizeBytes);
    gFileEntryReadThreadStateAndPathHashSize.pathHashSize = *(u32 *)gFileEntryPackedPathIndexBuffer.bytes;
    FS_OpenFile((u32)&gFileEntryArchiveFile, (u32)gFileEntryPcArchiveOpenPath);
    resetIndex = 0;
    goto c1;
b1:
    gFileEntries[resetIndex].state = 0;
    resetIndex++;
c1:
    if (resetIndex < FILE_ENTRY_SLOT_COUNT) goto b1;
    resetIndex = 0;
    goto c2;
b2:
    gFileEntryQueue[resetIndex] = 0xff;
    resetIndex++;
c2:
    if (resetIndex < 0x60) goto b2;
    gFileEntryReadThreadEnabled = 0;
}
#pragma pop

s32 FileEntry_GetFileSizeByPath(u32 pathAddress)
{
    s32 sizeBytes;
    FS_OpenFile((u32)&gFileEntryBlockingFile, pathAddress);
    sizeBytes = gFileEntryBlockingFile.end - gFileEntryBlockingFile.start;
    FS_CloseFile(&gFileEntryBlockingFile);
    return sizeBytes;
}

#pragma push
#pragma opt_common_subs off
void FileEntry_ReadFileBlocking(u32 pathAddress, u32 destinationAddress, u32 byteCount)
{
    FS_OpenFile((u32)&gFileEntryBlockingFile, pathAddress);
    FS_ReadFile((u32)&gFileEntryBlockingFile, destinationAddress, byteCount);
    FS_CloseFile(&gFileEntryBlockingFile);
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off



void FileEntry_ReadThreadMain(void)
{
    s32 queueIndex;
    FileEntrySlot *slot;
    s32 readBufferAddress;
    s32 remainingBytes;
    s32 chunkByteCount;
    FileEntryFsFile *archiveFile;
top:
    queueIndex = 0;
    goto cond;
body:
    if (gFileEntryQueue[queueIndex] == 0xff) goto next;
    slot = &gFileEntries[gFileEntryQueue[queueIndex]];
    if (slot->state != 2) goto next;
    gFileEntryQueue[queueIndex] = 0xff;
    if (slot->compressionType == 0) {
        readBufferAddress = slot->readDestinationAddress;
    } else {
        readBufferAddress = slot->packedReadScratchAddress;
    }
    remainingBytes = slot->readSize;
    archiveFile = &gFileEntryArchiveFile;
    FS_SeekFile(archiveFile, slot->archiveOffset + slot->readOffset, 0);
    for (;;) {
        gFileEntryReadThreadStateAndPathHashSize.readState = 1;
        chunkByteCount = gFileEntryReadChunkSize;
        if (remainingBytes > chunkByteCount) {
            remainingBytes -= chunkByteCount;
        } else {
            chunkByteCount = remainingBytes;
            remainingBytes = 0;
        }
        FS_ReadFile((u32)archiveFile, readBufferAddress, chunkByteCount);
        if (gFileEntryReadThreadStateAndPathHashSize.readState == 2) {
            gFileEntryReadThreadStateAndPathHashSize.readState = 0;
            AudioStream_YieldToThread();
        }
        gFileEntryReadThreadStateAndPathHashSize.readState = 0;
        if (remainingBytes <= 0) {
            break;
        }
        readBufferAddress += chunkByteCount;
    }
    if (slot->compressionType != 0) {
        switch (slot->compressionType) {
        case 0:
            break;
        case 1:
            MI_UncompressLZ8(slot->packedReadScratchAddress, slot->readDestinationAddress);
            break;
        case 2:
            MI_UncompressRL8(slot->packedReadScratchAddress, slot->readDestinationAddress);
            break;
        case 3:
        case 4:
            MI_UncompressHuffman(slot->packedReadScratchAddress, slot->readDestinationAddress);
            break;
        case 5:
        case 6:
        case 7:
            break;
        case 8:
            switch (*(u32 *)slot->packedReadScratchAddress & 0xf0) {
            case 0x10:
                MI_UncompressLZ8(slot->packedReadScratchAddress, slot->readDestinationAddress);
                break;
            case 0x20:
                MI_UncompressHuffman(slot->packedReadScratchAddress, slot->readDestinationAddress);
                break;
            case 0x30:
                MI_UncompressRL8(slot->packedReadScratchAddress, slot->readDestinationAddress);
                break;
            }
            break;
        }
    }
    slot->state = 3;
next:
    queueIndex++;
cond:
    if (queueIndex < FILE_ENTRY_SLOT_COUNT) goto body;
    CallbackQueue_YieldToWorkers();
    goto top;
}
#pragma pop

u32 FileEntry_HasFreeSlot(void)
{
    s32 slotCountdown;
    FileEntrySlot *slot;
    slot = gFileEntries;
    slotCountdown = FILE_ENTRY_SLOT_COUNT - 1;
    goto cond;
body:
    if (slot->state == 0) {
        return 1;
    }
    slotCountdown--;
    slot++;
cond:
    if (slotCountdown >= 0) goto body;
    return 0;
}

#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct {
    u32 usesSubEntryList : 1;
    u32 archiveOrListOffset : 25;
    u32 sizeLowBits : 6;
    u32 sizeHighBits : 17;
    u32 pad1 : 15;
    u32 thirdValueWords : 23;
    u32 pad2 : 9;
    u8 pad[0x24];
} PackedPathBucketView;



#define LE32(p) ((u32)(p)[0] + ((u32)(p)[1] << 8) + ((u32)(p)[2] << 16) + ((u32)(p)[3] << 24))

void FileEntry_ResolvePackedPathInfo(u8 *path, u32 *outSizeBytes, u32 *outArchiveOffset, u32 *outThirdValueBytes)
{
    PackedPathBucketView *bucketView;
    s32 subEntryIndex;
    s32 pathPosition;
    u8 *listCursor;
    u8 *entryCursor;
    u32 sizeWords;
    s32 subEntryCount;
    u32 sizeHighBits;
    u32 sizeLowBits;
    u32 thirdValueWords;
    s32 matchesPath;
    s32 pathLength;
    PackedPathBucketView bucket;
    s32 bucketIndex;
    u32 expectedPathByte;
    bucketView = &bucket;
    *(u32 *)((u8 *)bucketView + 8) = 0;
    pathLength = strlen((const char *)path);
    bucketIndex = FileEntry_HashPath((char *)path, gFileEntryReadThreadStateAndPathHashSize.pathHashSize);
    MI_CpuCopy8(gFileEntryPackedPathIndexBuffer.bytes + 8 + (u32)bucketIndex * 9, bucketView, 9);
    if (bucketView->usesSubEntryList == 0) {
        *outArchiveOffset = bucketView->archiveOrListOffset << 2;
        sizeHighBits = bucketView->sizeHighBits;
        sizeLowBits = bucketView->sizeLowBits;
        *outSizeBytes = ((sizeHighBits << 6) + sizeLowBits) << 2;
        *outThirdValueBytes = bucketView->thirdValueWords << 2;
        return;
    }
    subEntryIndex = 0;
    entryCursor = (u8 *)gFileEntryPackedPathIndexBuffer.address + bucketView->archiveOrListOffset;
    sizeHighBits = bucketView->sizeHighBits;
    subEntryCount = gFileEntryPackedPathIndexBuffer.bytes[bucketView->archiveOrListOffset];
    sizeLowBits = bucketView->sizeLowBits;
    sizeWords = (sizeHighBits << 6) + sizeLowBits;
    thirdValueWords = bucketView->thirdValueWords;
    listCursor = entryCursor + 1;
    goto cond;
body:
    entryCursor = listCursor;
    listCursor += 4;
    if (subEntryIndex != 0) {
        listCursor += 8;
    }
    matchesPath = 1;
    goto chk;
loop:
    pathPosition = listCursor[1];
    if (pathLength > pathPosition) {
        if (expectedPathByte != path[pathPosition]) {
            matchesPath = 0;
        }
    } else {
        matchesPath = 0;
    }
    listCursor += 2;
chk:
    expectedPathByte = listCursor[0];
    if (expectedPathByte != 0) goto loop;
    listCursor += 1;
    if (matchesPath != 0) {
        u32 archiveOffsetWords = LE32(entryCursor);
        if (subEntryIndex != 0) {
            u8 *fieldCursor = entryCursor + 4;
            sizeWords = LE32(fieldCursor);
            fieldCursor = entryCursor + 8;
            thirdValueWords = LE32(fieldCursor);
        }
        *outArchiveOffset = archiveOffsetWords << 2;
        *outSizeBytes = sizeWords << 2;
        *outThirdValueBytes = thirdValueWords << 2;
        return;
    }
    subEntryIndex++;
cond:
    if (subEntryIndex < subEntryCount) goto body;
}
#undef LE32
#pragma pop

#pragma push
#pragma opt_strength_reduction off



FileEntrySlot *FileEntry_Alloc(u32 pathAddress, u32 b)
{
    s32 slotIndex = 0;
    FileEntrySlot *slot;
    u32 resolvedSizes[2];
    u32 v;
    goto cond;
body:
    slot = &gFileEntries[slotIndex];
    if (gFileEntries[slotIndex].state == 0) {
        slot->slotIndex = slotIndex;
        FileEntry_ResolvePackedPathInfo((u8 *)pathAddress, &resolvedSizes[1], &slot->archiveOffset, &resolvedSizes[0]);
        if (resolvedSizes[0] != 0) {
            slot->sizeBytes = resolvedSizes[0];
            slot->compressionType = 8;
            slot->packedReadScratchSize = resolvedSizes[1];
        } else {
            slot->sizeBytes = resolvedSizes[1];
            slot->compressionType = 0;
            slot->packedReadScratchSize = 0;
        }
        slot->state = 1;
        slot->packedReadScratchAddress = 0;
        slot->queuePartition = 1;
        return slot;
    }
    slotIndex++;
cond:
    if (slotIndex < FILE_ENTRY_SLOT_COUNT) goto body;
    return 0;
}
#pragma pop

typedef struct {
    u32 compressionType : 3;
    u32 archiveOffsetWords : 24;
    u32 sizeLowBits : 5;
    u32 sizeHighBits : 16;
    u32 hi : 16;
} PackedFileIndexRecordView;



FileEntrySlot *FileEntry_OpenPacked(u8 *packedIndex, u32 archivePathAddress, s32 entryIndex, u32 queuePartition)
{
    u32 archiveSizeBytes;
    u32 archiveThirdValueBytes;
    u32 archiveBaseOffset;
    PackedFileIndexRecordView indexRecord;
    PackedFileIndexRecordView nextIndexRecord;
    s32 slotIndex;
    FileEntrySlot *slot;
    PackedFileIndexRecordView *indexRecordView;
    PackedFileIndexRecordView *nextIndexRecordView;
    MI_CpuFill8(&indexRecord, 0, 8);
    MI_CpuFill8(&nextIndexRecord, 0, 8);
    MI_CpuCopy8(packedIndex + 4 + entryIndex * 6, &indexRecord, 6);
    MI_CpuCopy8(packedIndex + 4 + (entryIndex + 1) * 6, &nextIndexRecord, 6);
    indexRecordView = &indexRecord;
    nextIndexRecordView = &nextIndexRecord;
    slot = gFileEntries;
    slotIndex = 0;
    goto cond;
body:
    if (slot->state == 0) {
        slot->slotIndex = slotIndex;
        FileEntry_ResolvePackedPathInfo((u8 *)archivePathAddress, &archiveSizeBytes, &archiveBaseOffset, &archiveThirdValueBytes);
        slot->compressionType = indexRecordView->compressionType;
        if (slot->compressionType == 0) {
            slot->sizeBytes = (nextIndexRecordView->archiveOffsetWords - indexRecordView->archiveOffsetWords) << 2;
            slot->packedReadScratchSize = 0;
        } else {
            slot->sizeBytes = (nextIndexRecordView->sizeLowBits + indexRecordView->sizeHighBits) << 7;
            slot->packedReadScratchSize = archiveSizeBytes;
        }
        slot->archiveOffset = archiveBaseOffset + (indexRecordView->archiveOffsetWords << 2);
        slot->state = 1;
        slot->packedReadScratchAddress = 0;
        slot->queuePartition = queuePartition;
        return slot;
    }
    slotIndex++;
    slot++;
cond:
    if (slotIndex < FILE_ENTRY_SLOT_COUNT) goto body;
    return 0;
}

void *FileEntry_Open(u32 pathAddress)
{
    return FileEntry_Alloc(pathAddress, 0);
}

#pragma push
#pragma opt_lifetimes off



FileEntrySlot *FileEntry_OpenAndRead(u32 pathAddress, u32 heapId)
{
    FileEntrySlot *slot = FileEntry_Alloc(pathAddress, 0);
    s32 fileSizeBytes = FileEntry_GetSize(slot);
    s32 fromFront;
    s32 allocationSizeBytes = fileSizeBytes;
    fromFront = fileSizeBytes < 0 ? 0 : (allocationSizeBytes = fileSizeBytes, 1);
    if (allocationSizeBytes < 0) allocationSizeBytes = -allocationSizeBytes;
    slot->readDestinationAddress = Mem_AllocFromHeap(heapId, allocationSizeBytes, 1, fromFront);
    FileEntry_StartRead(slot, slot->readDestinationAddress, fileSizeBytes);
    return slot;
}
#pragma pop

u32 FileEntry_GetSize(FileEntrySlot *entry)
{
    return entry->sizeBytes;
}

#pragma push
#pragma opt_strength_reduction off


void FileEntry_Enqueue(FileEntrySlot *slot)
{
    s32 queueSlotIndex = 0;
    if ((s8)slot->queuePartition == 0) {
        goto c1;
    b1:
        if (gFileEntryQueue[queueSlotIndex] == 0xff) goto d1;
        queueSlotIndex++;
    c1:
        if (queueSlotIndex < 0x10) goto b1;
    d1:
        if (queueSlotIndex == 0x60) {
            slot->queuePartition = 1;
        }
    }
    if ((s8)slot->queuePartition == 1) {
        queueSlotIndex = 0x10;
        goto c2;
    b2:
        if (gFileEntryQueue[queueSlotIndex] == 0xff) goto d2;
        queueSlotIndex++;
    c2:
        if (queueSlotIndex < 0x60) goto b2;
    d2: ;
    }
    gFileEntryQueue[queueSlotIndex] = slot->slotIndex;
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off



void FileEntry_Unqueue(FileEntrySlot *slot)
{
    s32 queueSlotIndex = 0;
    goto cond;
body:
    if (gFileEntryQueue[queueSlotIndex] == slot->slotIndex) {
        gFileEntryQueue[queueSlotIndex] = 0xff;
        return;
    }
    queueSlotIndex++;
cond:
    if (queueSlotIndex < 0x60) goto body;
}
#pragma pop

void FileEntry_StartRead(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount)
{
    entry->readDestinationAddress = destinationAddress;
    entry->readOffset = 0;
    entry->readSize = byteCount;
    entry->state = 2;
    FileEntry_Enqueue(entry);
}

void FileEntry_StartReadRange(FileEntrySlot *entry, u32 destinationAddress, u32 fileOffsetBytes, u32 byteCount)
{
    entry->readDestinationAddress = destinationAddress;
    entry->readOffset = fileOffsetBytes;
    entry->readSize = byteCount;
    entry->state = 2;
    FileEntry_Enqueue(entry);
}

void FileEntry_ReadBlocking(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount)
{
    entry->readDestinationAddress = destinationAddress;
    entry->readOffset = 0;
    entry->readSize = byteCount;
    entry->state = 2;
    FileEntry_Enqueue(entry);
    do {
        CallbackQueue_WaitForVBlanks(1);
    } while (FileEntry_IsDone(entry) != 1);
}

void FileEntry_Close(FileEntrySlot *slot)
{
    FileEntry_Unqueue(slot);
    slot->state = 0;
}

u32 FileEntry_IsDone(FileEntrySlot *entry)
{
    return entry->state == 3;
}

u32 FileEntry_AreAllDone(void)
{
    s32 slotCountdown;
    FileEntrySlot *slot;
    slot = gFileEntries;
    slotCountdown = FILE_ENTRY_SLOT_COUNT - 1;
    goto cond;
body:
    if (slot->state != 0) {
        if (FileEntry_IsDone(slot) == 0) {
            return 0;
        }
    }
    slotCountdown--;
    slot++;
cond:
    if (slotCountdown >= 0) goto body;
    return 1;
}

u32 FileEntry_GetPackedReadScratchSize(const u32 *packedIndex)
{
    return *packedIndex;
}

void FileEntry_SetPackedReadScratchBuffer(FileEntrySlot *entry, u32 packedReadScratchBuffer)
{
    entry->packedReadScratchAddress = packedReadScratchBuffer;
}

void FileEntry_SetReadChunkSize(s32 readChunkSize)
{
    gFileEntryReadChunkSize = readChunkSize;
}
