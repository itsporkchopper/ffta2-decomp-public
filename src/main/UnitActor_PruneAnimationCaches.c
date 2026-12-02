#include "types.h"
#include "unit_actor.h"
extern u32 UnitActor_ResolveAnimationResource(UnitActor *actor, u32 x, BOOL f);
extern UnitActorAnimationCacheEntry *List_FindByKey(UnitActorAnimationCacheEntry *node, u32 k);
extern UnitActorAnimationCacheEntry *List_Remove(UnitActorAnimationCacheEntry *l, UnitActorAnimationCacheEntry *n);
extern UnitActorAnimationCacheEntry *List_Prepend(UnitActorAnimationCacheEntry *l, UnitActorAnimationCacheEntry *n);
extern void UnitActor_TryReleaseAnimationCacheForNonzeroMode(UnitActorManager *actorManager, UnitActor *actor);
extern void UnitActor_TryReleaseAnimationCacheForModeZero(UnitActorManager *actorManager, UnitActor *actor);

s32 UnitActor_PruneAnimationCaches(UnitActorManager *actorManager, UnitActor *actor, u32 animationId)
{
    u32 resourceId;
    UnitActorAnimationCacheEntry *entry;
    resourceId = UnitActor_ResolveAnimationResource(actor, animationId, (actor->flags & 4) != 0);
    if (actor->animationEntry != 0 && actor->animationEntry->cacheKey != (animationId | (resourceId << 16))) return 0;
    entry = List_FindByKey(actor->animationCacheList1, animationId);
    if (entry != 0) {
        actor->animationCacheList1 = List_Remove(actor->animationCacheList1, entry);
        UnitActor_TryReleaseAnimationCacheForNonzeroMode(actorManager, actor);
        actor->animationCacheList1 = List_Prepend(actor->animationCacheList1, entry);
    } else {
        entry = List_FindByKey(actor->animationCacheList0, animationId | (resourceId << 16));
        if (entry != 0) {
            actor->animationCacheList0 = List_Remove(actor->animationCacheList0, entry);
            UnitActor_TryReleaseAnimationCacheForModeZero(actorManager, actor);
            actor->animationCacheList0 = List_Prepend(actor->animationCacheList0, entry);
        }
    }
    return 1;
}
