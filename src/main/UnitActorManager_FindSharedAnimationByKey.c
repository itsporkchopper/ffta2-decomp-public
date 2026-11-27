#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct N { u8 pad[0x10]; I *p10; } N;
typedef struct S { struct S *next; u8 pad[0x74]; N *f78; N *f7c; } S;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a0]; S *f5a0; } W;

extern N *UnitActor_FindAnimationListNodeByKey(N *, u32);

I *UnitActorManager_FindSharedAnimationByKey(W *w, u32 v)
{
    I *i;
    N *n;
    S *s = w->f5a0;
    goto cond;
body:
    n = UnitActor_FindAnimationListNodeByKey(s->f78, v);
    if (n != 0) {
        i = n->p10;
        if (i->f144 & 0x100000) return i;
    }
    n = UnitActor_FindAnimationListNodeByKey(s->f7c, v);
    if (n != 0) {
        i = n->p10;
        if (i->f144 & 0x100000) return i;
    }
    s = s->next;
cond:
    if (s != 0) goto body;
    return 0;
}
