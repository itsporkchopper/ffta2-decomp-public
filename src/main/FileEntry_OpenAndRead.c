#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    s8 state;
    u8 f1;
    u8 idx;
    u8 type;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} Ent;

extern Ent *FileEntry_Alloc(u32 a, u32 b);
extern s32 FileEntry_GetSize(Ent *e);
extern u32 Mem_AllocFromHeap(u32 a, s32 b, u32 c, s32 d);
extern void FileEntry_StartRead(Ent *e, u32 p, s32 n);

Ent *FileEntry_OpenAndRead(u32 a, u32 b)
{
    Ent *e = FileEntry_Alloc(a, 0);
    s32 n = FileEntry_GetSize(e);
    s32 f;
    s32 m = n;
    f = n < 0 ? 0 : (m = n, 1);
    if (m < 0) m = -m;
    e->f10 = Mem_AllocFromHeap(b, m, 1, f);
    FileEntry_StartRead(e, e->f10, n);
    return e;
}
