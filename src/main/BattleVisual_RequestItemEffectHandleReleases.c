#include "types.h"
#pragma opt_strength_reduction off

typedef struct { void *p; u32 b; u32 c; } E;
typedef struct { s32 n; E e[1]; } L;

extern void Efx_RequestHandleRelease(void *p);
extern void ResourceHeap_ReleaseAllocatedRegion(void);

void BattleVisual_RequestItemEffectHandleReleases(L *l)
{
    s32 i = 0;
    goto cond;
body:
    Efx_RequestHandleRelease(l->e[i].p);
    i++;
cond:
    if (i < ((volatile L *)l)->n) goto body;
    ResourceHeap_ReleaseAllocatedRegion();
}
