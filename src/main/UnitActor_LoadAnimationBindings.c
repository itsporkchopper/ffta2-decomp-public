#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 UnitActor_LoadAnimationCacheEntry(UnitActorManager *, UnitActor *, u32, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActorManager_SetAnimationPaused(UnitActorManager *, UnitActor *, u32);
extern UnitActorAnimationCacheEntry *UnitActor_FindCacheEntryWithoutInstance(UnitActor *);
extern void *List_FindByKey(void *, void *);
extern void *List_Remove(void *, void *);
extern void *List_Append(void *, void *);
extern void *UnitActor_GetUnit(UnitActor *);
extern u32 Unit_UsesThreeByTwoFootprint(void *);
extern void SpriteAnim_DetachInstance(SpriteAnimation *, void *);
extern void SpriteAnim_AttachInstance(SpriteAnimation *, void *);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
u32 UnitActor_LoadAnimationBindings(UnitActorManager *actorManager, UnitActor *actor, u32 animationId, u32 skipFrameGraphicsPreload, u32 preloadMode, u32 useAuxiliaryGraphicsBuffer, u8 direction, u32 secondaryLayerPaletteLoadingEnabled, u32 paletteUpdatesEnabled)
{
    u32 loadStatus;
    UnitActorAnimationCacheEntry *attachedEntry;
    s32 i;
    UnitActorAnimationCacheEntry *entryCursor;
    u32 instanceOffset;
    if (actor->flags & 0x100) {
        loadStatus = UnitActor_LoadAnimationCacheEntry(actorManager, actor, animationId, skipFrameGraphicsPreload, preloadMode, useAuxiliaryGraphicsBuffer, direction, (actor->flags & 4) != 0, secondaryLayerPaletteLoadingEnabled, paletteUpdatesEnabled);
    } else {
        loadStatus = UnitActor_LoadAnimationCacheEntry(actorManager, actor, animationId, skipFrameGraphicsPreload, preloadMode, useAuxiliaryGraphicsBuffer, direction, (actor->flags & 4) != 0, secondaryLayerPaletteLoadingEnabled, paletteUpdatesEnabled);
        if (useAuxiliaryGraphicsBuffer != 0) {
            UnitActor_LoadAnimationCacheEntry(actorManager, actor, animationId, skipFrameGraphicsPreload, 1, useAuxiliaryGraphicsBuffer, direction, (actor->flags & 4) == 0, secondaryLayerPaletteLoadingEnabled, paletteUpdatesEnabled);
        }
    }
    if (preloadMode != 0) return loadStatus;
    if (loadStatus != 0) UnitActorManager_SetAnimationPaused(actorManager, actor, 0);
    if (actor->animationEntry != 0) {
        if (actor->animationEntry->animation->instances == 0) {
            attachedEntry = UnitActor_FindCacheEntryWithoutInstance(actor);
            if (attachedEntry != 0) {
                attachedEntry->animation->instances = List_Remove(attachedEntry->animation->instances, &actor->instance);
            }
            actor->animationEntry->animation->instances = &actor->instance;
        } else if (List_FindByKey(actor->animationEntry->animation->instances, &actor->instance) == 0) {
            attachedEntry = UnitActor_FindCacheEntryWithoutInstance(actor);
            if (attachedEntry != 0) {
                attachedEntry->animation->instances = List_Remove(attachedEntry->animation->instances, &actor->instance);
            }
            actor->animationEntry->animation->instances = List_Append(actor->animationEntry->animation->instances, &actor->instance);
        }
    }
    if (Unit_UsesThreeByTwoFootprint(UnitActor_GetUnit(actor)) != 0) {
        i = 0;
        goto cond;
    body:
        if (actorManager->projectionAnimationEntries[i] != 0) {
            instanceOffset = i * 0x54;
            if (List_FindByKey(actorManager->projectionAnimationEntries[i]->animation->instances, actorManager->projectionInstances + instanceOffset) == 0) {
                entryCursor = actorManager->projectionCacheHeads[i];
                goto icond;
            ibody:
#ifdef BUGFIX
                if (List_FindByKey(entryCursor->animation->instances, actorManager->projectionInstances + instanceOffset) != 0) {
                    SpriteAnim_DetachInstance(entryCursor->animation, actorManager->projectionInstances + instanceOffset);
                }
#else
                //! @bug The search checks only the cache head and can leave the projection attached to its previous animation.
                if (List_FindByKey(actorManager->projectionCacheHeads[i]->animation->instances, actorManager->projectionInstances + instanceOffset) != 0) {
                    SpriteAnim_DetachInstance(actorManager->projectionCacheHeads[i]->animation, actorManager->projectionInstances + instanceOffset);
                }
#endif
                entryCursor = entryCursor->next;
            icond:
                if (entryCursor != 0) goto ibody;
                SpriteAnim_AttachInstance(actorManager->projectionAnimationEntries[i]->animation, actorManager->projectionInstances + instanceOffset);
            }
        }
        i++;
    cond:
        if (i < 5) goto body;
    }
    return loadStatus;
}
