#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_loop_invariants off

#include "unit_projection_footprint_tables.h"
extern u32 UnitActorManager_ResolveProjectionAnimationId(u32, u32);
extern UnitActorAnimationCacheEntry *List_FindByKey(UnitActorAnimationCacheEntry *, u32);
extern UnitActorAnimationCacheEntry *UnitActorManager_AcquireAnimationCacheEntry(UnitActorManager *, UnitActor *);
extern SpriteAnimation *SpriteAnim_Create(u32, u32, u32, u32, u32);
extern void SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(SpriteAnimation *, u32);
extern void SpriteAnim_SetPaused(SpriteAnimation *, u32);
extern void SpriteAnim_AddToActiveList(u32, SpriteAnimation *);
extern UnitActorAnimationCacheEntry *List_Prepend(UnitActorAnimationCacheEntry *, UnitActorAnimationCacheEntry *);
extern BOOL SpriteAnim_AreResourcesReady(SpriteAnimation *);

BOOL UnitActorManager_LoadProjectionAnimationCacheEntries(UnitActorManager *actorManager, u32 resourceId, u32 animationId, u32 skipFrameGraphicsPreload, u32 useAuxiliaryGraphicsBuffer, u32 secondaryLayerPaletteLoadingEnabled)
{
    UnitActorAnimationCacheEntry *projectionEntries[5];
    UnitActorAnimationCacheEntry *acquiredEntry;
    BOOL allEntriesReady;
    u32 projectionAnimationId;
    UnitActorAnimationCacheEntry *createdEntry;
    const u16 *projectionResourceIds = gUnitActorProjectionSpriteResourceIds.projectionSpriteResourceIds;
    UnitActor *recycleActor;
    s32 projectionIndex;
    if (resourceId != 0x91) return 1;
    allEntriesReady = 1;
    projectionIndex = 0;
    goto cond;
body:
    projectionAnimationId = UnitActorManager_ResolveProjectionAnimationId((u16)animationId, projectionIndex);
    projectionEntries[projectionIndex] = List_FindByKey(actorManager->projectionCacheHeads[projectionIndex], projectionAnimationId | (projectionResourceIds[projectionIndex] << 16));
    if (projectionEntries[projectionIndex] == 0) {
        allEntriesReady = 0;
        acquiredEntry = projectionEntries[projectionIndex] = UnitActorManager_AcquireAnimationCacheEntry(actorManager, 0);
        if (acquiredEntry == 0) {
            recycleActor = actorManager->activeActorHead;
            goto c2;
        b2:
            if (actorManager->projectionActor != recycleActor) {
                acquiredEntry = projectionEntries[projectionIndex] = UnitActorManager_AcquireAnimationCacheEntry(actorManager, recycleActor);
                if (acquiredEntry != 0) goto d2;
            }
            recycleActor = recycleActor->next;
        c2:
            if (recycleActor != 0) goto b2;
        d2:
            if (acquiredEntry == 0) goto next;
        }
        createdEntry = projectionEntries[projectionIndex];
        createdEntry->animation = SpriteAnim_Create(actorManager->spriteAnimManager, projectionResourceIds[projectionIndex], projectionAnimationId, skipFrameGraphicsPreload == 0, useAuxiliaryGraphicsBuffer);
        SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(createdEntry->animation, secondaryLayerPaletteLoadingEnabled);
        SpriteAnim_SetPaused(createdEntry->animation, 1);
        createdEntry->cacheKey = projectionAnimationId | (projectionResourceIds[projectionIndex] << 16);
        SpriteAnim_AddToActiveList(actorManager->spriteAnimManager, createdEntry->animation);
        createdEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
        actorManager->projectionCacheHeads[projectionIndex] = List_Prepend(actorManager->projectionCacheHeads[projectionIndex], createdEntry);
    } else {
        if (SpriteAnim_AreResourcesReady(projectionEntries[projectionIndex]->animation) == 0) allEntriesReady = 0;
    }
next:
    projectionIndex++;
cond:
    if (projectionIndex < 5) goto body;
    return allEntriesReady;
}
