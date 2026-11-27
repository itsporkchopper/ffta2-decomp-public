#include "types.h"

typedef struct { s32 a; void *b; } E;

extern s32 FileEntry_IsDone(s32);
extern void FileEntry_Close(s32);
extern void Mem_Free(void *);

static inline void fr(void *p)
{
    if (p != 0) {
        Mem_Free(p);
    }
}

#pragma opt_strength_reduction off
s32 FileEntry_PollFourLoadRecords(E *e)
{
    s32 i, n;
    E *p;
    n = 0;
    i = 0;
    goto cond;
body:
    p = &e[i];
    if (e[i].a == 0) goto next;
    if (FileEntry_IsDone(e[i].a) != 1) {
        n++;
        goto next;
    }
    FileEntry_Close(p->a);
    p->a = 0;
    if (p->b != 0) {
        fr(p->b);
        p->b = 0;
    }
next:
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
#pragma opt_strength_reduction reset
