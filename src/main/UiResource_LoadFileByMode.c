#include "types.h"
extern s32 FileEntry_OpenAndRead(s32, u32 heapId);
extern s32 FileEntry_Open(s32);
extern s32 FileEntry_GetSize(s32);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_ReadBlocking(s32, s32, s32);
extern void FileEntry_Close(s32);
s32 UiResource_LoadFileByMode(s32 path, s32 heapId, s32 mode) {
    s32 fileEntry, buffer = 0, fileSize, fromFront, readSize;
    if (mode == 1) {
        return FileEntry_OpenAndRead(path, heapId);
    }
    fileEntry = FileEntry_Open(path);
    fileSize = FileEntry_GetSize(fileEntry);
    if (fileSize > 0) {
        readSize = fileSize;
        fromFront = fileSize < 0 ? buffer : (readSize = fileSize, 1);
        buffer = Mem_AllocFromHeap(heapId, readSize >= 0 ? readSize : -readSize, 2, fromFront);
        FileEntry_ReadBlocking(fileEntry, buffer, readSize);
    }
    FileEntry_Close(fileEntry);
    return buffer;
}
