#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern const char gBattleLowScriptPathFmt[];
extern void OS_SPrintf(char *, const char *, s32);
extern void *File_OpenForRead(char *, u32 *, T *);
extern void FileEntry_StartRead(void *, u32, u32);
extern s32 FileEntry_IsDone(void *);
extern void FileEntry_Close(void *);
u32 BattleScript_LoadLowScriptBlocking(s32 a, u32 (*f)(u32), T *t)
{
    u32 sz;
    char buf[0x104];
    void *h;
    u32 r;
    OS_SPrintf(buf, gBattleLowScriptPathFmt, a);
    h = File_OpenForRead(buf, &sz, t);
    if (h == 0) return 0;
    r = f(sz);
    FileEntry_StartRead(h, r, sz);
    do {
        t->f0c(1);
    } while (FileEntry_IsDone(h) == 0);
    t->f0c(1);
    FileEntry_Close(h);
    return r;
}
