#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern UnitActorAnimationCacheEntry *UnitActor_FindAnimationListNodeByKey(UnitActorAnimationCacheEntry *, u32);

SpriteAnimation *UnitActorManager_FindSharedAnimationByKey(UnitActorManager *actorManager, u32 cacheKey)
{
    SpriteAnimation *animation;
    UnitActorAnimationCacheEntry *entry;
    UnitActor *actor = actorManager->activeActorHead;
    goto cond;
body:
    entry = UnitActor_FindAnimationListNodeByKey(actor->animationCacheList0, cacheKey);
    if (entry != 0) {
        animation = entry->animation;
        if (animation->flags & SPRITE_ANIMATION_FLAG_SHARED) return animation;
    }
    entry = UnitActor_FindAnimationListNodeByKey(actor->animationCacheList1, cacheKey);
    if (entry != 0) {
        animation = entry->animation;
        if (animation->flags & SPRITE_ANIMATION_FLAG_SHARED) return animation;
    }
    actor = actor->next;
cond:
    if (actor != 0) goto body;
    return 0;
}
