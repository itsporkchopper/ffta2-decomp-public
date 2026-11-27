#include "types.h"

typedef struct { u8 pad[8]; s32 referenceCount; u8 pad2[0x144 - 0xc]; u32 animationFlags; } SpriteAnimationAccess;
typedef struct AnimationCacheEntryAccess { struct AnimationCacheEntryAccess *next; u8 pad[8]; u32 cacheKey; SpriteAnimationAccess *animation; } AnimationCacheEntryAccess;
typedef struct ActorAnimationAccess {
    u8 pad[0x74];
    AnimationCacheEntryAccess *animationEntry;
    AnimationCacheEntryAccess *f78;
    AnimationCacheEntryAccess *f7c;
    u8 pad2[0xf4 - 0x80];
    u8 bf4;
} ActorAnimationAccess;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a4]; u32 spriteManager; } ActorManagerAccess;

extern void *UnitActor_GetUnit(ActorAnimationAccess *);
extern u32 Unit_UsesMovementModeTwo(void *);
extern u32 UnitActor_ResolveAnimationResource(ActorAnimationAccess *, u32, u32);
extern u32 UnitActorManager_LoadProjectionAnimationCacheEntries(ActorManagerAccess *, u32, u32, u32, u32, u32);
extern AnimationCacheEntryAccess *List_FindByKey(AnimationCacheEntryAccess *, u32);
extern AnimationCacheEntryAccess *List_Remove(AnimationCacheEntryAccess *, AnimationCacheEntryAccess *);
extern AnimationCacheEntryAccess *List_Prepend(AnimationCacheEntryAccess *, AnimationCacheEntryAccess *);
extern BOOL SpriteAnim_AreResourcesReady(SpriteAnimationAccess *);
extern void SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(SpriteAnimationAccess *, u32);
extern void SpriteAnim_SetPaused(SpriteAnimationAccess *, u32);
extern void SpriteAnim_TransferRenderState(u32, SpriteAnimationAccess *, SpriteAnimationAccess *);
extern void SpriteAnim_AddToActiveList(u32, SpriteAnimationAccess *);
extern BOOL SpriteAnim_HasDirectionBankLayers(SpriteAnimationAccess *, u32);
extern void UnitActorManager_SetAnimationFrame(ActorManagerAccess *, ActorAnimationAccess *, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(ActorAnimationAccess *, u32);
extern void UnitActor_PollPaletteReady(ActorManagerAccess *, ActorAnimationAccess *);
extern void UnitActor_ApplyAnimationDirection(ActorAnimationAccess *, AnimationCacheEntryAccess *, u32, u32);
extern void UnitActor_UpdateAnimationLayerResourceSuppression(ActorAnimationAccess *, AnimationCacheEntryAccess *, u32);
extern void UnitActorManager_BindProjectionAnimations(ActorManagerAccess *, ActorAnimationAccess *, u32, u32);
extern AnimationCacheEntryAccess *UnitActorManager_AcquireAnimationCacheEntry(ActorManagerAccess *, ActorAnimationAccess *);
extern void UnitActor_RefreshAnimationPaletteOffset(ActorAnimationAccess *);
extern u32 Unit_GetProperty(void *, u32);
extern void UnitActor_UpdateAnimationPaletteOffset(ActorAnimationAccess *, AnimationCacheEntryAccess *);
extern SpriteAnimationAccess *UnitActorManager_FindSharedAnimationByKey(ActorManagerAccess *, u32);
extern SpriteAnimationAccess *SpriteAnim_Create(u32, u32, u32, u32, u32);

static inline BOOL bit20(ActorAnimationAccess *actor) { return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 0x20) != 0; }

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
u32 UnitActor_LoadAnimationCacheEntry(ActorManagerAccess *manager, ActorAnimationAccess *actor, u32 animationId, u32 b, u32 preloadMode, u32 p5, u32 direction, u32 p7, u32 p8, u32 paletteUpdatesEnabled)
{
    u32 registerAnimation;
    u32 resourceId;
    u32 projectionsReady;
    s32 cacheIndex;
    AnimationCacheEntryAccess *entry;
    u32 entryReady;
    SpriteAnimationAccess *animation;
    if (p7 != 0) {
        if (Unit_UsesMovementModeTwo(UnitActor_GetUnit(actor)) == 0) return 1;
    }
    registerAnimation = 1;
    if (animationId == 0xff) {
        if (actor->animationEntry != 0) actor->animationEntry->animation->animationFlags &= ~1;
        return 1;
    }
    resourceId = UnitActor_ResolveAnimationResource(actor, (u16)animationId, p7);
    if (resourceId == 0xffff) {
        actor->animationEntry = 0;
        return 1;
    }
    projectionsReady = UnitActorManager_LoadProjectionAnimationCacheEntries(manager, resourceId, animationId, b, p5, p8);
    if (projectionsReady == 0 && preloadMode == 0) return 0;
    cacheIndex = 0;
    goto lcond;
lbody:
    if (cacheIndex == 0) {
        entry = List_FindByKey(actor->f78, animationId | (resourceId << 16));
    } else {
        entry = List_FindByKey(actor->f7c, animationId | (resourceId << 16));
    }
    if (entry == 0) goto lnext;
    if (actor->bf4 & 2) {
        entry->animation->animationFlags |= 0x40000000;
    } else {
        entry->animation->animationFlags &= ~0x40000000;
    }
    SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(entry->animation, p8);
    if (preloadMode == 0 && entry == actor->animationEntry) {
        UnitActorManager_SetAnimationFrame(manager, actor, 0);
        UnitActor_SetPaletteUpdatesEnabled(actor, paletteUpdatesEnabled);
        return 1;
    }
    entryReady = 0;
    if (SpriteAnim_AreResourcesReady(entry->animation) && projectionsReady != 0) goto l790;
    if (entry != actor->animationEntry) {
        entry->animation->animationFlags &= ~1;
    }
    goto l8c4;
l790:
    if (cacheIndex == 0) {
        actor->f78 = List_Remove(actor->f78, entry);
        actor->f78 = List_Prepend(actor->f78, entry);
    } else {
        actor->f7c = List_Remove(actor->f7c, entry);
        actor->f7c = List_Prepend(actor->f7c, entry);
    }
    if (preloadMode != 0 && entry != actor->animationEntry) {
        entry->animation->animationFlags &= ~1;
        goto l8c4;
    }
    if (actor->animationEntry != 0 && entry != actor->animationEntry) {
        SpriteAnim_TransferRenderState(manager->spriteManager, entry->animation, actor->animationEntry->animation);
    }
    if (preloadMode == 0 && actor->animationEntry != 0) {
        actor->animationEntry->animation->animationFlags &= ~1;
    }
    entryReady = 1;
    if (preloadMode == 0) {
        entry->animation->animationFlags |= 1;
        entry->animation->animationFlags &= ~0x80;
        if (SpriteAnim_HasDirectionBankLayers(entry->animation, direction) == 0) direction = 0;
        UnitActor_ApplyAnimationDirection(actor, entry, direction, 0);
        actor->animationEntry = entry;
        UnitActor_PollPaletteReady(manager, actor);
        UnitActor_SetPaletteUpdatesEnabled(actor, paletteUpdatesEnabled);
        UnitActorManager_SetAnimationFrame(manager, actor, 0);
    }
l8c4:
    UnitActor_UpdateAnimationLayerResourceSuppression(actor, entry, (u16)animationId);
    if (entryReady != 0 && preloadMode == 0) UnitActorManager_BindProjectionAnimations(manager, actor, resourceId, animationId);
    return entryReady;
lnext:
    cacheIndex++;
lcond:
    if (cacheIndex < 2) goto lbody;
    entry = UnitActorManager_AcquireAnimationCacheEntry(manager, actor);
    if (entry == 0) return 0;
    UnitActor_RefreshAnimationPaletteOffset(actor);
    if (!bit20(actor)) {
        entry->animation = SpriteAnim_Create(manager->spriteManager, resourceId, animationId, b == 0, p5);
        SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(entry->animation, p8);
        SpriteAnim_SetPaused(entry->animation, 1);
    } else {
        animation = UnitActorManager_FindSharedAnimationByKey(manager, animationId | (resourceId << 16));
        entry->animation = animation;
        if (animation != 0) {
            registerAnimation = 0;
            animation->referenceCount++;
        } else {
            entry->animation = SpriteAnim_Create(manager->spriteManager, resourceId, animationId, b == 0, p5);
            SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled(entry->animation, p8);
            SpriteAnim_SetPaused(entry->animation, 1);
            entry->animation->animationFlags |= 0x100000;
        }
    }
    UnitActor_UpdateAnimationPaletteOffset(actor, entry);
    if (actor->bf4 & 2) {
        entry->animation->animationFlags |= 0x40000000;
    } else {
        entry->animation->animationFlags &= ~0x40000000;
    }
    entry->cacheKey = animationId | (resourceId << 16);
    if (preloadMode != 0) {
        entry->animation->animationFlags &= ~1;
    } else {
        if (SpriteAnim_AreResourcesReady(entry->animation)) {
            if (actor->animationEntry != 0) {
                SpriteAnim_TransferRenderState(manager->spriteManager, entry->animation, actor->animationEntry->animation);
            }
            if (preloadMode == 0 && actor->animationEntry != 0) {
                actor->animationEntry->animation->animationFlags &= ~1;
            }
            actor->animationEntry = entry;
            UnitActor_PollPaletteReady(manager, actor);
            UnitActor_SetPaletteUpdatesEnabled(actor, paletteUpdatesEnabled);
        }
        entry->animation->animationFlags |= 1;
        entry->animation->animationFlags &= ~0x80;
    }
    if (registerAnimation != 0) SpriteAnim_AddToActiveList(manager->spriteManager, entry->animation);
    if (b != 0) {
        actor->f7c = List_Prepend(actor->f7c, entry);
    } else {
        actor->f78 = List_Prepend(actor->f78, entry);
    }
    if (SpriteAnim_HasDirectionBankLayers(entry->animation, direction) == 0) direction = 0;
    UnitActor_ApplyAnimationDirection(actor, entry, direction, 0);
    UnitActor_UpdateAnimationLayerResourceSuppression(actor, entry, (u16)animationId);
    return 0;
}
