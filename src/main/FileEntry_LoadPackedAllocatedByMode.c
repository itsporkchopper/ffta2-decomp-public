#include "types.h"
typedef struct { u8 pad[0x10]; s32 readDestinationAddress; } FileEntryReadView;
extern FileEntryReadView *FileEntry_OpenPacked(s32, s32, s32, s32);
extern s32 FileEntry_GetSize(FileEntryReadView *);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_StartRead(FileEntryReadView *, s32, s32);
extern void FileEntry_ReadBlocking(FileEntryReadView *, s32, s32);
extern void FileEntry_Close(FileEntryReadView *);
s32 FileEntry_LoadPackedAllocatedByMode(s32 packedIndexAddress, s32 archivePathAddress, s32 entryIndex, s32 heapId, s32 mode, s32 queuePartition) {
    FileEntryReadView *fileEntry;
    s32 destinationAddress, fileSizeBytes, fromFront, readByteCount;
    destinationAddress = 0;
    fileEntry = FileEntry_OpenPacked(packedIndexAddress, archivePathAddress, entryIndex, *(s8 *)&queuePartition);
    fileSizeBytes = FileEntry_GetSize(fileEntry);
    if (mode == 1) {
        readByteCount = fileSizeBytes;
        fromFront = fileSizeBytes < 0 ? destinationAddress : (readByteCount = fileSizeBytes, 1);
        destinationAddress = Mem_AllocFromHeap(heapId, readByteCount >= 0 ? readByteCount : -readByteCount, 2, fromFront);
        FileEntry_StartRead(fileEntry, destinationAddress, readByteCount);
        fileEntry->readDestinationAddress = destinationAddress;
        return (s32)fileEntry;
    }
    if (fileSizeBytes > 0) {
        readByteCount = fileSizeBytes;
        fromFront = fileSizeBytes < 0 ? destinationAddress : (readByteCount = fileSizeBytes, 1);
        destinationAddress = Mem_AllocFromHeap(heapId, readByteCount >= 0 ? readByteCount : -readByteCount, 2, fromFront);
        FileEntry_ReadBlocking(fileEntry, destinationAddress, readByteCount);
    }
    FileEntry_Close(fileEntry);
    return destinationAddress;
}
