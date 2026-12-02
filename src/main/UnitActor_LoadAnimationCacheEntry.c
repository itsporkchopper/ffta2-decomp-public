#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void *UnitActor_GetUnit(UnitActor *);
extern u32 Unit_UsesMovementModeTwo(void *);
extern u32 UnitActor_ResolveAnimationResource(UnitActor *actor, u32 animationId, s32 useAlternateResource);
extern u32 UnitActorManager_LoadProjectionAnimationCacheEntries(UnitActorManager *, u32, u32, u32, u32, u32);
extern UnitActorAnimationCacheEntry *List_FindByKey(UnitActorAnimationCacheEntry *, u32);
extern UnitActorAnimationCacheEntry *List_Remove(UnitActorAnimationCacheEntry *, UnitActorAnimationCacheEntry *);
extern UnitActorAnimationCacheEntry *List_Prepend(UnitActorAnimationCacheEntry *, UnitActorAnimationCacheEntry *);
extern BOOL SpriteAnim_AreResourcesReady(SpriteAnimation *);
extern void SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(SpriteAnimation *, u32);
extern void SpriteAnim_SetPaused(SpriteAnimation *, u32);
extern void SpriteAnim_TransferRenderState(u32, SpriteAnimation *, SpriteAnimation *);
extern void SpriteAnim_AddToActiveList(u32, SpriteAnimation *);
extern BOOL SpriteAnim_HasDirectionBankLayers(SpriteAnimation *, u32);
extern void UnitActorManager_SetAnimationFrame(UnitActorManager *, UnitActor *, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(UnitActor *, u32);
extern void UnitActor_PollPaletteReady(UnitActorManager *, UnitActor *);
extern void UnitActor_ApplyAnimationDirection(UnitActor *, UnitActorAnimationCacheEntry *, u32, u32);
extern void UnitActor_UpdateAnimationLayerResourceSuppression(UnitActor *, UnitActorAnimationCacheEntry *, u32);
extern void UnitActorManager_BindProjectionAnimations(UnitActorManager *, UnitActor *, u32, u32);
extern UnitActorAnimationCacheEntry *UnitActorManager_AcquireAnimationCacheEntry(UnitActorManager *, UnitActor *);
extern void UnitActor_RefreshAnimationPaletteOffset(UnitActor *);
extern u32 Unit_GetProperty(void *, u32);
extern void UnitActor_UpdateAnimationPaletteOffset(UnitActor *, UnitActorAnimationCacheEntry *);
extern SpriteAnimation *UnitActorManager_FindSharedAnimationByKey(UnitActorManager *, u32);
extern SpriteAnimation *SpriteAnim_Create(u32, u32, u32, u32, u32);

static inline BOOL bit20(UnitActor *actor) { return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 0x20) != 0; }

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
u32 UnitActor_LoadAnimationCacheEntry(UnitActorManager *actorManager, UnitActor *actor, u32 animationId, u32 skipFrameGraphicsPreload, u32 preloadMode, u32 useAuxiliaryGraphicsBuffer, u32 direction, u32 p7, u32 secondaryLayerPaletteLoadingEnabled, u32 paletteUpdatesEnabled)
{
    u32 registerAnimation;
    u32 resourceId;
    u32 projectionsReady;
    s32 cacheIndex;
    UnitActorAnimationCacheEntry *entry;
    u32 entryReady;
    SpriteAnimation *animation;
    if (p7 != 0) {
        if (Unit_UsesMovementModeTwo(UnitActor_GetUnit(actor)) == 0) return 1;
    }
    registerAnimation = 1;
    if (animationId == 0xff) {
        if (actor->animationEntry != 0) actor->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
        return 1;
    }
    resourceId = UnitActor_ResolveAnimationResource(actor, (u16)animationId, p7);
    if (resourceId == 0xffff) {
        actor->animationEntry = 0;
        return 1;
    }
    projectionsReady = UnitActorManager_LoadProjectionAnimationCacheEntries(actorManager, resourceId, animationId, skipFrameGraphicsPreload, useAuxiliaryGraphicsBuffer, secondaryLayerPaletteLoadingEnabled);
    if (projectionsReady == 0 && preloadMode == 0) return 0;
    cacheIndex = 0;
    goto lcond;
lbody:
    if (cacheIndex == 0) {
        entry = List_FindByKey(actor->animationCacheList0, animationId | (resourceId << 16));
    } else {
        entry = List_FindByKey(actor->animationCacheList1, animationId | (resourceId << 16));
    }
    if (entry == 0) goto lnext;
    if (actor->unk_f4 & 2) {
        entry->animation->flags |= SPRITE_ANIMATION_FLAG_NO_REUSE_TEXTURE_UPLOAD;
    } else {
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_NO_REUSE_TEXTURE_UPLOAD;
    }
    SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(entry->animation, secondaryLayerPaletteLoadingEnabled);
    if (preloadMode == 0 && entry == actor->animationEntry) {
        UnitActorManager_SetAnimationFrame(actorManager, actor, 0);
        UnitActor_SetPaletteUpdatesEnabled(actor, paletteUpdatesEnabled);
        return 1;
    }
    entryReady = 0;
    if (SpriteAnim_AreResourcesReady(entry->animation) && projectionsReady != 0) goto l790;
    if (entry != actor->animationEntry) {
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
    }
    goto l8c4;
l790:
    if (cacheIndex == 0) {
        actor->animationCacheList0 = List_Remove(actor->animationCacheList0, entry);
        actor->animationCacheList0 = List_Prepend(actor->animationCacheList0, entry);
    } else {
        actor->animationCacheList1 = List_Remove(actor->animationCacheList1, entry);
        actor->animationCacheList1 = List_Prepend(actor->animationCacheList1, entry);
    }
    if (preloadMode != 0 && entry != actor->animationEntry) {
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
        goto l8c4;
    }
    if (actor->animationEntry != 0 && entry != actor->animationEntry) {
        SpriteAnim_TransferRenderState(actorManager->spriteAnimManager, entry->animation, actor->animationEntry->animation);
    }
    if (preloadMode == 0 && actor->animationEntry != 0) {
        actor->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
    }
    entryReady = 1;
    if (preloadMode == 0) {
        entry->animation->flags |= SPRITE_ANIMATION_FLAG_ENABLED;
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_FINISHED;
        if (SpriteAnim_HasDirectionBankLayers(entry->animation, direction) == 0) direction = 0;
        UnitActor_ApplyAnimationDirection(actor, entry, direction, 0);
        actor->animationEntry = entry;
        UnitActor_PollPaletteReady(actorManager, actor);
        UnitActor_SetPaletteUpdatesEnabled(actor, paletteUpdatesEnabled);
        UnitActorManager_SetAnimationFrame(actorManager, actor, 0);
    }
l8c4:
    UnitActor_UpdateAnimationLayerResourceSuppression(actor, entry, (u16)animationId);
    if (entryReady != 0 && preloadMode == 0) UnitActorManager_BindProjectionAnimations(actorManager, actor, resourceId, animationId);
    return entryReady;
lnext:
    cacheIndex++;
lcond:
    if (cacheIndex < 2) goto lbody;
    entry = UnitActorManager_AcquireAnimationCacheEntry(actorManager, actor);
    if (entry == 0) return 0;
    UnitActor_RefreshAnimationPaletteOffset(actor);
    if (!bit20(actor)) {
        entry->animation = SpriteAnim_Create(actorManager->spriteAnimManager, resourceId, animationId, skipFrameGraphicsPreload == 0, useAuxiliaryGraphicsBuffer);
        SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(entry->animation, secondaryLayerPaletteLoadingEnabled);
        SpriteAnim_SetPaused(entry->animation, 1);
    } else {
        animation = UnitActorManager_FindSharedAnimationByKey(actorManager, animationId | (resourceId << 16));
        entry->animation = animation;
        if (animation != 0) {
            registerAnimation = 0;
            animation->referenceCount++;
        } else {
            entry->animation = SpriteAnim_Create(actorManager->spriteAnimManager, resourceId, animationId, skipFrameGraphicsPreload == 0, useAuxiliaryGraphicsBuffer);
            SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(entry->animation, secondaryLayerPaletteLoadingEnabled);
            SpriteAnim_SetPaused(entry->animation, 1);
            entry->animation->flags |= SPRITE_ANIMATION_FLAG_SHARED;
        }
    }
    UnitActor_UpdateAnimationPaletteOffset(actor, entry);
    if (actor->unk_f4 & 2) {
        entry->animation->flags |= SPRITE_ANIMATION_FLAG_NO_REUSE_TEXTURE_UPLOAD;
    } else {
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_NO_REUSE_TEXTURE_UPLOAD;
    }
    entry->cacheKey = animationId | (resourceId << 16);
    if (preloadMode != 0) {
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
    } else {
        if (SpriteAnim_AreResourcesReady(entry->animation)) {
            if (actor->animationEntry != 0) {
                SpriteAnim_TransferRenderState(actorManager->spriteAnimManager, entry->animation, actor->animationEntry->animation);
            }
            if (preloadMode == 0 && actor->animationEntry != 0) {
                actor->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
            }
            actor->animationEntry = entry;
            UnitActor_PollPaletteReady(actorManager, actor);
            UnitActor_SetPaletteUpdatesEnabled(actor, paletteUpdatesEnabled);
        }
        entry->animation->flags |= SPRITE_ANIMATION_FLAG_ENABLED;
        entry->animation->flags &= ~SPRITE_ANIMATION_FLAG_FINISHED;
    }
    if (registerAnimation != 0) SpriteAnim_AddToActiveList(actorManager->spriteAnimManager, entry->animation);
    if (skipFrameGraphicsPreload != 0) {
        actor->animationCacheList1 = List_Prepend(actor->animationCacheList1, entry);
    } else {
        actor->animationCacheList0 = List_Prepend(actor->animationCacheList0, entry);
    }
    if (SpriteAnim_HasDirectionBankLayers(entry->animation, direction) == 0) direction = 0;
    UnitActor_ApplyAnimationDirection(actor, entry, direction, 0);
    UnitActor_UpdateAnimationLayerResourceSuppression(actor, entry, (u16)animationId);
    return 0;
}
