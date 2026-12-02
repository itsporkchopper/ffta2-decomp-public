#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern void *UnitActor_GetUnit(void *actor);
extern s32 Unit_UsesThreeByTwoFootprint(void *unit);
extern void *List_Remove(void *head, void *node);
extern void *List_FindByKey(void *node, void *key);
extern void SpriteAnim_Release(u32 manager, SpriteAnimation *animation);
extern void Mem_Free(void *ptr);
extern void UnitActor_RemoveStatusIconEntryByUnit(void *unitAddress);
extern void UnitActor_ReleasePaletteBuffer(void *actor);
extern void Task_Kill(u32 task);
extern void Battle_CancelTileSearchRequest(u32 request);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);

#pragma opt_common_subs off
#pragma opt_lifetimes off
void UnitActor_Release(UnitActorManager *actorManager, UnitActor *actor)
{
    UnitActorAnimationCacheEntry *entry;
    UnitActorAnimationCacheEntry *nextEntry;
    s32 i;
    if (Unit_UsesThreeByTwoFootprint(UnitActor_GetUnit(actor)) != 0) {
        i = 0;
        goto c1;
    b1:
        entry = actorManager->projectionCacheHeads[i];
        goto c2;
    b2:
        actorManager->projectionCacheHeads[i] = List_Remove(actorManager->projectionCacheHeads[i], entry);
        SpriteAnim_Release(actorManager->spriteAnimManager, entry->animation);
        entry->animation = 0;
        entry->cacheKey = 0;
        entry = actorManager->projectionCacheHeads[i];
    c2:
        if (entry != 0) goto b2;
        i++;
    c1:
        if (i < 5) goto b1;
        Mem_Free(actorManager->projectionAnimationEntries);
        Mem_Free(actorManager->projectionInstances);
        actorManager->projectionInstances = 0;
        actorManager->projectionAnimationEntries = 0;
        actorManager->projectionActor = 0;
    }
    UnitActor_RemoveStatusIconEntryByUnit(UnitActor_GetUnit(actor));
    UnitActor_ReleasePaletteBuffer(actor);
    actorManager->activeActorHead = List_Remove(actorManager->activeActorHead, actor);
    entry = actor->animationCacheList0;
    goto c3;
b3:
    nextEntry = entry->next;
    actor->animationCacheList0 = List_Remove(actor->animationCacheList0, entry);
    if (List_FindByKey(entry->animation->instances, &actor->instanceNext) != 0) {
        entry->animation->instances = List_Remove(entry->animation->instances, &actor->instanceNext);
    }
    SpriteAnim_Release(actorManager->spriteAnimManager, entry->animation);
    entry->animation = 0;
    entry->cacheKey = 0;
    entry = nextEntry;
c3:
    if (entry != 0) goto b3;
    if (actor->task != 0) {
        Task_Kill(actor->task);
        actor->task = 0;
    }
    entry = actor->animationCacheList1;
    goto c4;
b4:
    nextEntry = entry->next;
    actor->animationCacheList1 = List_Remove(actor->animationCacheList1, entry);
    if (List_FindByKey(entry->animation->instances, &actor->instanceNext) != 0) {
        entry->animation->instances = List_Remove(entry->animation->instances, &actor->instanceNext);
    }
    SpriteAnim_Release(actorManager->spriteAnimManager, entry->animation);
    entry->animation = 0;
    entry->cacheKey = 0;
    entry = nextEntry;
c4:
    if (entry != 0) goto b4;
    if (actor->movementPath != 0) Mem_Free(actor->movementPath);
    if (actor->tileSearchRequest != 0) {
        Battle_CancelTileSearchRequest((u32)actor->tileSearchRequest);
        Mem_Free(actor->tileSearchRequest);
    }
    if (actor->paletteBuffer != 0) Mem_Free((void *)actor->paletteBuffer);
    MI_CpuFill8(actor, 0, sizeof(UnitActor));
}
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
