#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern UnitActorAnimationCacheEntry *List_Remove(UnitActorAnimationCacheEntry *head, UnitActorAnimationCacheEntry *node);
extern void UnitActorManager_ReleaseProjectionAnimationCacheEntries(UnitActorManager *actorManager, u32 animationId);
extern void SpriteAnim_Release(u32 manager, SpriteAnimation *animation);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);

s32 UnitActor_TryReleaseAnimationCacheForNonzeroMode(UnitActorManager *actorManager, UnitActor *actor)
{
    UnitActorAnimationCacheEntry *entry = actor->animationCacheList1;
    UnitActorAnimationCacheEntry *releasedEntry;
    goto c1;
b1:
    if (entry == actor->animationEntry) return 0;
    entry = entry->next;
c1:
    if (entry != 0) goto b1;
    goto c2;
b2:
    releasedEntry = actor->animationCacheList1;
    actor->animationCacheList1 = List_Remove(releasedEntry, releasedEntry);
    if (actorManager->projectionActor == actor) UnitActorManager_ReleaseProjectionAnimationCacheEntries(actorManager, (u16)releasedEntry->cacheKey);
    SpriteAnim_Release(actorManager->spriteAnimManager, releasedEntry->animation);
    MI_CpuFill8(releasedEntry, 0, sizeof(UnitActorAnimationCacheEntry));
c2:
    if (((volatile UnitActor *)actor)->animationCacheList1 != 0) goto b2;
    return 1;
}
