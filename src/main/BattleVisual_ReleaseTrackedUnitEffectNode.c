#include "types.h"

typedef struct { void *next; u8 pad[0xc]; u32 f10; } N;
typedef struct { void *f0; N *f4; } L;

extern void EfxCommon_ReleaseHandle(u32 a);
extern N *List_Remove(N *head, N *n);
extern void Mem_Free(void *p);

void BattleVisual_ReleaseTrackedUnitEffectNode(L *l, N *n)
{
    EfxCommon_ReleaseHandle(n->f10);
    l->f4 = List_Remove(l->f4, n);
    Mem_Free(n);
}
