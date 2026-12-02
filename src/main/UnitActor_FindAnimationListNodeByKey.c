#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

UnitActorAnimationCacheEntry *UnitActor_FindAnimationListNodeByKey(UnitActorAnimationCacheEntry *entry, u32 key)
{
    goto cond;
body:
    if (entry->animation != 0 && entry->animation->cacheKey == key) return entry;
    entry = entry->next;
cond:
    if (entry != 0) goto body;
    return 0;
}
