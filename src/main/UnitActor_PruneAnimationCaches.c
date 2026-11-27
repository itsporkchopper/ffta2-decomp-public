#include "types.h"
typedef struct AnimationCacheNodeAccess { struct AnimationCacheNodeAccess *next; u32 f4, f8; u32 cacheKey; u32 f10; } AnimationCacheNodeAccess;
typedef struct { u8 pad[0x74]; AnimationCacheNodeAccess *animationEntry; AnimationCacheNodeAccess *f78; AnimationCacheNodeAccess *f7c; u8 pad2[0x5a]; u16 actorFlags; } ActorCacheAccess;
extern u32 UnitActor_ResolveAnimationResource(ActorCacheAccess *o, u32 x, BOOL f);
extern AnimationCacheNodeAccess *List_FindByKey(AnimationCacheNodeAccess *l, u32 k);
extern AnimationCacheNodeAccess *List_Remove(AnimationCacheNodeAccess *l, AnimationCacheNodeAccess *n);
extern AnimationCacheNodeAccess *List_Prepend(AnimationCacheNodeAccess *l, AnimationCacheNodeAccess *n);
extern void UnitActor_TryReleaseAnimationCacheForNonzeroMode(void *a, ActorCacheAccess *o);
extern void UnitActor_TryReleaseAnimationCacheForModeZero(void *a, ActorCacheAccess *o);

s32 UnitActor_PruneAnimationCaches(void *manager, ActorCacheAccess *actor, u32 animationId)
{
    u32 resourceId;
    AnimationCacheNodeAccess *entry;
    resourceId = UnitActor_ResolveAnimationResource(actor, animationId, (actor->actorFlags & 4) != 0);
    if (actor->animationEntry != 0 && actor->animationEntry->cacheKey != (animationId | (resourceId << 16))) return 0;
    entry = List_FindByKey(actor->f7c, animationId);
    if (entry != 0) {
        actor->f7c = List_Remove(actor->f7c, entry);
        UnitActor_TryReleaseAnimationCacheForNonzeroMode(manager, actor);
        actor->f7c = List_Prepend(actor->f7c, entry);
    } else {
        entry = List_FindByKey(actor->f78, animationId | (resourceId << 16));
        if (entry != 0) {
            actor->f78 = List_Remove(actor->f78, entry);
            UnitActor_TryReleaseAnimationCacheForModeZero(manager, actor);
            actor->f78 = List_Prepend(actor->f78, entry);
        }
    }
    return 1;
}
