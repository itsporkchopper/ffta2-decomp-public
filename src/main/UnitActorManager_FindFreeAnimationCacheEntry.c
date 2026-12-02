#include "types.h"
#include "unit_actor.h"
#pragma opt_strength_reduction off
UnitActorAnimationCacheEntry *UnitActorManager_FindFreeAnimationCacheEntry(UnitActorManager *actorManager)
{
    u32 i = 0;
    goto cond;
body:
    if (actorManager->animationCacheEntries[i].animation == 0) return &actorManager->animationCacheEntries[i];
    i++;
cond:
    if (i < UNIT_ACTOR_ANIMATION_CACHE_ENTRY_COUNT) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
