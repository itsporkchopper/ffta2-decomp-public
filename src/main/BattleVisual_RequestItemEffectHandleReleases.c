#include "types.h"
#pragma opt_strength_reduction off

typedef struct { void *effectHandle; u32 b; u32 c; } ItemEffectResourceEntry;
typedef struct { s32 entryCount; ItemEffectResourceEntry entries[1]; } ItemEffectResourceList;

extern void Efx_RequestHandleRelease(void *handle);
extern void ResourceHeap_ReleaseAllocatedRegion(void);

void BattleVisual_RequestItemEffectHandleReleases(ItemEffectResourceList *itemEffectResources)
{
    s32 i = 0;
    goto cond;
body:
    Efx_RequestHandleRelease(itemEffectResources->entries[i].effectHandle);
    i++;
cond:
    if (i < ((volatile ItemEffectResourceList *)itemEffectResources)->entryCount) goto body;
    ResourceHeap_ReleaseAllocatedRegion();
}
