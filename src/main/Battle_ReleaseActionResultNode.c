#include "types.h"
extern void Battle_ReleaseUnitResultNode(void *o, s32 v);
extern s32 List_Remove(s32 a, void *b);
extern void Mem_Free(void *a);
typedef struct { u8 pad[0x14]; s32 f14; } P;
typedef struct { u8 pad[0x3c]; s32 f3c; s32 f40; s32 f44; } O;
void Battle_ReleaseActionResultNode(P *p, O *o)
{
    s32 v;
    v = o->f40;
    goto c1;
b1: Battle_ReleaseUnitResultNode(o, v);
    v = o->f40;
c1: if (v != 0) goto b1;
    v = o->f3c;
    goto c2;
b2: Battle_ReleaseUnitResultNode(o, v);
    v = o->f3c;
c2: if (v != 0) goto b2;
    v = o->f44;
    goto c3;
b3: Battle_ReleaseUnitResultNode(o, v);
    v = o->f44;
c3: if (v != 0) goto b3;
    p->f14 = List_Remove(p->f14, o);
    Mem_Free(o);
}
