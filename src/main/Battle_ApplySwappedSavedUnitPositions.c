#include "types.h"
typedef struct N { struct N *next; u8 pad[0xc]; u32 f10, f14; u8 f18, f19, f1a, f1b; } N;
typedef struct { u8 pad[0xa8]; N *list; } S;
typedef struct { u8 pad[8]; u8 f8, f9; } T;
extern T *Unit_GetProperty(u32, u32);
void Battle_ApplySwappedSavedUnitPositions(S *s)
{
    N *n = s->list;
    T *t;
    goto cond;
body:
    t = Unit_GetProperty(n->f14, 1);
    t->f8 = n->f18;
    t->f9 = n->f19;
    t = Unit_GetProperty(n->f10, 1);
    t->f8 = n->f1a;
    t->f9 = n->f1b;
    n = n->next;
cond:
    if (n != 0) goto body;
}
