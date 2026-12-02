#include "types.h"

extern s32 FileEntry_Open(u32 pathAddress);
extern s32 FileEntry_GetSize(s32 entry);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_ReadBlocking(s32, s32, s32);
extern void FileEntry_Close(s32);

s32 FileEntry_LoadAllocatedBlocking(u32 pathAddress)
{
    s32 fileEntryAddress, fileSizeBytes, destinationAddress;
    fileEntryAddress = FileEntry_Open(pathAddress);
    fileSizeBytes = FileEntry_GetSize(fileEntryAddress);
    destinationAddress = Mem_AllocFromHeap(0, fileSizeBytes >= 0 ? fileSizeBytes : -fileSizeBytes, 5, 0);
    FileEntry_ReadBlocking(fileEntryAddress, destinationAddress, fileSizeBytes);
    FileEntry_Close(fileEntryAddress);
    return destinationAddress;
}
