#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
u32 UnitActor_GetAnimationIdOrNone(UnitActor *actor)
{
    UnitActorAnimationCacheEntry *entry = actor->animationEntry;
    if (entry == 0) return 0xff;
    return entry->animation->animationId;
}
