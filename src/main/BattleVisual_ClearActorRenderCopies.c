#include "types.h"

typedef struct N { struct N *next; u8 pad[0x68]; u32 f6c; } N;
typedef struct { N *f0; } L;

extern N *List_Remove(N *head, N *n);
extern void UnitActor_SetPositionSourceByUnit(u32 a, u32 b);
extern void Mem_Free(void *p);

void BattleVisual_ClearActorRenderCopies(L *l)
{
    N *n = l->f0;
    N *nx;
    u32 z = 0;
    goto cond;
body:
    nx = n->next;
    l->f0 = List_Remove(l->f0, n);
    UnitActor_SetPositionSourceByUnit(n->f6c, z);
    Mem_Free(n);
    n = nx;
cond:
    if (n != 0) goto body;
}
