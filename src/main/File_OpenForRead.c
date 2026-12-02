#include "types.h"
extern void FileEntry_WaitForFreeSlot(u32 task);
extern u32 FileEntry_Open(u32 pathAddress);
extern u32 FileEntry_GetSize(u32 entry);
extern void FileEntry_Close(u32 slot);
u32 File_OpenForRead(u32 path, u32 *sizeOut, u32 task)
{
    u32 fileEntry;
    FileEntry_WaitForFreeSlot(task);
    fileEntry = FileEntry_Open(path);
    *sizeOut = FileEntry_GetSize(fileEntry);
    if (*sizeOut == 0) {
        FileEntry_Close(fileEntry);
        fileEntry = 0;
    }
    return fileEntry;
}
