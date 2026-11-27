#include "types.h"
extern void Battle_ReleaseActionResultNode(void *p, s32 o);
extern s32 List_Remove(s32 a, void *b);
extern void Mem_Free(void *a);
typedef struct { u8 pad[0x14]; s32 f14; void *f18; } P;
void Battle_ReleaseActionList(P *p)
{
    void *q;
    s32 v;
    if (p == 0) return;
    v = p->f14;
    goto c1;
b1: Battle_ReleaseActionResultNode(p, v);
    v = p->f14;
c1: if (v != 0) goto b1;
    q = p->f18;
    goto c2;
b2:
    p->f18 = (void *)List_Remove((s32)q, q);
    Mem_Free(q);
    q = p->f18;
c2: if (q != 0) goto b2;
    if (p != 0) Mem_Free(p);
}
