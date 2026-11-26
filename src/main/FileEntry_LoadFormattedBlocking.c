#include "types.h"
typedef struct { u8 pad[0xc]; s32 (*fn)(s32); } O;
typedef struct { s32 f0; s32 f4; } T;
extern void OS_SPrintf(void *);
extern s32 FileEntry_HasFreeSlot(s32);
extern s32 FileEntry_Open(void *);
extern s32 FileEntry_GetSize(s32);
extern void FileEntry_Close(s32);
extern s32 Mem_AllocHeap5(void);
extern void FileEntry_StartRead(s32, s32, s32);
extern s32 FileEntry_IsDone(s32);
s32 FileEntry_LoadFormattedBlocking(O *o, s32 a, s32 b, T *t)
{
    u8 buf[0x104];
    s32 r;
    OS_SPrintf(buf);
    while (FileEntry_HasFreeSlot(o->fn(1)) == 0) {
    }
    t->f0 = FileEntry_Open(buf);
    r = FileEntry_GetSize(t->f0);
    if (r == 0) {
        FileEntry_Close(t->f0);
        t->f0 = 0;
        return FileEntry_LoadFormattedBlocking(o, a, b, t);
    }
    t->f4 = Mem_AllocHeap5();
    FileEntry_StartRead(t->f0, t->f4, r);
    do {
        o->fn(1);
    } while (FileEntry_IsDone(t->f0) == 0);
    FileEntry_Close(t->f0);
    t->f0 = 0;
    r = t->f4;
    t->f4 = 0;
    return r;
}
