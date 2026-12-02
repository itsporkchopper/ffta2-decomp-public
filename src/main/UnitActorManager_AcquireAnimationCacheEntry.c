#include "types.h"
#include "unit_actor.h"

extern BOOL UnitActorManager_ShouldPreferRecycledAnimationCacheEntry(UnitActorManager *);
extern UnitActorAnimationCacheEntry *UnitActorManager_FindFreeAnimationCacheEntry(UnitActorManager *);
extern UnitActorAnimationCacheEntry *UnitActor_RecycleAnimationCacheEntry(UnitActorManager *, UnitActor *);

UnitActorAnimationCacheEntry *UnitActorManager_AcquireAnimationCacheEntry(UnitActorManager *actorManager, UnitActor *actor)
{
    UnitActorAnimationCacheEntry *entry = 0;
    UnitActor *recycleActor;
    if (!UnitActorManager_ShouldPreferRecycledAnimationCacheEntry(actorManager) || actor == 0) {
        entry = UnitActorManager_FindFreeAnimationCacheEntry(actorManager);
    }
    if (actor == 0) return entry;
    if (entry == 0) {
        entry = UnitActor_RecycleAnimationCacheEntry(actorManager, actor);
        if (entry == 0) {
            recycleActor = actorManager->activeActorHead;
            goto cond;
        body:
            if (recycleActor != actor) {
                entry = UnitActor_RecycleAnimationCacheEntry(actorManager, recycleActor);
                if (entry != 0) goto out;
            }
            recycleActor = recycleActor->next;
        cond:
            if (recycleActor != 0) goto body;
        out:
            if (entry == 0) entry = UnitActorManager_FindFreeAnimationCacheEntry(actorManager);
        }
    }
    return entry;
}
