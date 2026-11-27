#include "types.h"
typedef struct { u8 pad[0x10]; s32 f10; } S;
extern S *FileEntry_OpenPacked(s32, s32, s32, s32);
extern s32 FileEntry_GetSize(S *);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_StartRead(S *, s32, s32);
extern void FileEntry_ReadBlocking(S *, s32, s32);
extern void FileEntry_Close(S *);
s32 FileEntry_LoadPackedAllocatedByMode(s32 a, s32 b, s32 c, s32 d, s32 mode, s32 x) {
    S *s;
    s32 r4, r6, f, m;
    r4 = 0;
    s = FileEntry_OpenPacked(a, b, c, *(s8 *)&x);
    r6 = FileEntry_GetSize(s);
    if (mode == 1) {
        m = r6;
        f = r6 < 0 ? r4 : (m = r6, 1);
        r4 = Mem_AllocFromHeap(d, m >= 0 ? m : -m, 2, f);
        FileEntry_StartRead(s, r4, m);
        s->f10 = r4;
        return (s32)s;
    }
    if (r6 > 0) {
        m = r6;
        f = r6 < 0 ? r4 : (m = r6, 1);
        r4 = Mem_AllocFromHeap(d, m >= 0 ? m : -m, 2, f);
        FileEntry_ReadBlocking(s, r4, m);
    }
    FileEntry_Close(s);
    return r4;
}
