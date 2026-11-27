#include "types.h"
extern void UnitActor_SetTileVertexColorUpdatesEnabled(void *n, s32 f);
typedef struct N { struct N *next; } N;
typedef struct { u8 p[0x2000]; u8 q[0x5a0]; N *f5a0; } A;
void UnitActorManager_SetTileVertexColorUpdatesEnabled(A *a, s32 f)
{
    N *n = a->f5a0;
    goto cond;
body:
    UnitActor_SetTileVertexColorUpdatesEnabled(n, f);
    n = n->next;
cond:
    if (n != 0) goto body;
}
