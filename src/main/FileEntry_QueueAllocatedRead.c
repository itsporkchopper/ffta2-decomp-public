#include "types.h"

typedef struct { s32 a; s32 b; } E;

extern void FileEntry_PollFourLoadRecords(E *);
extern s32 FileEntry_HasFreeSlot(void);
extern s32 FileEntry_Open(s32);
extern s32 FileEntry_GetSize(void);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_StartRead(s32, s32, s32);

#pragma opt_strength_reduction off
s32 FileEntry_QueueAllocatedRead(E *e, s32 kind, s32 x, s32 *out)
{
    s32 i;
    E *p;
    s32 r;
    s32 v;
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
    p->a = FileEntry_Open(x);
    v = FileEntry_GetSize();
    switch (kind) {
    case 6:
        r = Mem_AllocFromHeap(6, v >= 0 ? v : -v, 5, 1);
        break;
    case 5:
        r = Mem_AllocFromHeap(5, v >= 0 ? v : -v, 5, 0);
        break;
    default:
        r = Mem_AllocFromHeap(kind, v >= 0 ? v : -v, 5, 0);
        break;
    }
    FileEntry_StartRead(p->a, r, v);
    if (out != 0) *out = v;
    return r;
}
#pragma opt_strength_reduction reset
