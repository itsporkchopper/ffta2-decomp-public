#include "types.h"
extern void FileEntry_WaitForFreeSlot(u32 a);
extern u32 FileEntry_Open(u32 a);
extern u32 FileEntry_GetSize(u32 a);
extern void FileEntry_Close(u32 a);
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
