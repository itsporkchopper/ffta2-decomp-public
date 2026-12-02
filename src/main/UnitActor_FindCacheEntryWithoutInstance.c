#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void *List_FindByKey(void *, void *);

UnitActorAnimationCacheEntry *UnitActor_FindCacheEntryWithoutInstance(UnitActor *actor)
{
    UnitActorAnimationCacheEntry *entry = actor->animationCacheList0;
    for (;;) {
        if (List_FindByKey(entry->animation->instances, &actor->instanceNext) == 0) return entry;
        entry = entry->next;
    }
}
