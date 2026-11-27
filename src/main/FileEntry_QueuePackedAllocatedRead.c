#include "types.h"

typedef struct { s32 a; s32 b; } E;

extern void FileEntry_PollFourLoadRecords(E *);
extern s32 FileEntry_HasFreeSlot(void);
extern s32 FileEntry_OpenPacked(s32, s32, s32, s32);
extern s32 FileEntry_GetPackedReadScratchSize(s32);
extern void FileEntry_SetPackedReadScratchBuffer(s32, s32);
extern s32 FileEntry_GetSize(s32);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_StartRead(s32, s32, s32);

#pragma opt_strength_reduction off
s32 FileEntry_QueuePackedAllocatedRead(E *e, s32 kind, s32 x, s32 y, s32 z, s32 *out)
{
    s32 i, w;
    E *p;

    FileEntry_PollFourLoadRecords(e);
    if (FileEntry_HasFreeSlot() < 1) return 0;
    i = 0;
    goto cond;
body:
    p = &e[i];
    if (e[i].a == 0) goto found;
    i++;
cond:
    if (i < 4) goto body;
found:
    if (i == 4) return 0;
    p->b = 0;
    p->a = FileEntry_OpenPacked(x, y, z, 1);
    w = FileEntry_GetPackedReadScratchSize(x);
    if (w != 0) {
        p->b = Mem_AllocFromHeap(6, w >= 0 ? w : -w, 5, 1);
        FileEntry_SetPackedReadScratchBuffer(p->a, p->b);
    }
    y = FileEntry_GetSize(p->a);
    switch (kind) {
    case 6:
        kind = Mem_AllocFromHeap(6, y >= 0 ? y : -y, 5, 1);
        break;
    case 5:
        kind = Mem_AllocFromHeap(5, y >= 0 ? y : -y, 5, 0);
        break;
    default:
        kind = Mem_AllocFromHeap(kind, y >= 0 ? y : -y, 5, 0);
        break;
    }
    FileEntry_StartRead(p->a, kind, y);
    if (out != 0) *out = y;
    return kind;
}
#pragma opt_strength_reduction reset
