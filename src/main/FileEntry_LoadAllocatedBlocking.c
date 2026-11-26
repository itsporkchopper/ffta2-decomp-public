#include "types.h"

extern s32 FileEntry_Open(void);
extern s32 FileEntry_GetSize(void);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_ReadBlocking(s32, s32, s32);
extern void FileEntry_Close(s32);

s32 FileEntry_LoadAllocatedBlocking(void)
{
    s32 a, v, r;
    a = FileEntry_Open();
    v = FileEntry_GetSize();
    r = Mem_AllocFromHeap(0, v >= 0 ? v : -v, 5, 0);
    FileEntry_ReadBlocking(a, r, v);
    FileEntry_Close(a);
    return r;
}
