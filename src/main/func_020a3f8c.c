#include "types.h"
extern s32 FileEntry_OpenAndRead(s32);
extern s32 FileEntry_Open(s32);
extern s32 FileEntry_GetSize(s32);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_ReadBlocking(s32, s32, s32);
extern void FileEntry_Close(s32);
s32 func_020a3f8c(s32 a, s32 b, s32 m) {
    s32 r4, r5 = 0, r6, f, mm;
    if (m == 1) {
        return FileEntry_OpenAndRead(a);
    }
    r4 = FileEntry_Open(a);
    r6 = FileEntry_GetSize(r4);
    if (r6 > 0) {
        mm = r6;
        f = r6 < 0 ? r5 : (mm = r6, 1);
        r5 = Mem_AllocFromHeap(b, mm >= 0 ? mm : -mm, 2, f);
        FileEntry_ReadBlocking(r4, r5, mm);
    }
    FileEntry_Close(r4);
    return r5;
}
