#include "types.h"
extern u32 File_OpenForRead(u32 path, u32 *sizeOut, u32 task);
extern void FileEntry_StartRead(u32 entry, u32 destinationAddress, u32 byteCount);
extern void File_WaitForRead(u32 fileEntry, u32 task);
extern void FileEntry_Close(u32 slot);
u32 File_ReadWithAllocator(u32 path, u32 *sizeOut, u32 task, u32 (*allocBuffer)(u32))
{
    u32 fileEntry, buffer;
    fileEntry = File_OpenForRead(path, sizeOut, task);
    if (fileEntry == 0) return 0;
    buffer = allocBuffer(*sizeOut);
    FileEntry_StartRead(fileEntry, buffer, *sizeOut);
    File_WaitForRead(fileEntry, task);
    FileEntry_Close(fileEntry);
    return buffer;
}
