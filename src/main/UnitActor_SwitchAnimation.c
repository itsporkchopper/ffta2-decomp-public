#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern s32 UnitActor_GetDirection(UnitActor *actor);
extern s32 UnitActor_LoadAnimation(void *actorManager, UnitActor *actor, s32 animationId, s32 skipFrameGraphicsPreload, s32 useAuxiliaryGraphicsBuffer, s32 secondaryLayerPaletteLoadingEnabled);
extern void UnitActorManager_SetAnimationPaused(void *actorManager, UnitActor *actor, s32 paused);
extern s32 SpriteAnim_HasDirectionBankLayers(SpriteAnimation *animation, s32 requestedBank);
extern void UnitActor_ApplyAnimationDirection(UnitActor *actor, UnitActorAnimationCacheEntry *cacheEntry, s32 direction, s32 x);
extern s32 UnitActor_IsAnimationDirectionCompatible(UnitActor *actor, UnitActorAnimationCacheEntry *cacheEntry, s32 direction);
extern void SpriteAnim_SetFrame(SpriteAnimation *animation, s32 commandIndex);

s32 UnitActor_SwitchAnimation(void *manager, UnitActor *actor, s32 animationId, s32 direction, s32 skipFrameGraphicsPreload, s32 useAuxiliaryGraphicsBuffer, s32 secondaryLayerPaletteLoadingEnabled)
{
    s32 animationChanged = 0;
    if (direction == 0xff) direction = UnitActor_GetDirection(actor);
    if (actor->animationEntry == 0) {
        if (animationId == 0xff) return 1;
        if (UnitActor_LoadAnimation(manager, actor, animationId, skipFrameGraphicsPreload, useAuxiliaryGraphicsBuffer, secondaryLayerPaletteLoadingEnabled) != 0) {
            if (actor->animationEntry == 0) return 1;
            UnitActorManager_SetAnimationPaused(manager, actor, 0);
            if (SpriteAnim_HasDirectionBankLayers(actor->animationEntry->animation, direction) == 0) direction = 0;
            UnitActor_ApplyAnimationDirection(actor, actor->animationEntry, direction, 1);
            return 1;
        }
        return 0;
    }
    if (actor->animationEntry->animation->animationId != animationId) {
        if (UnitActor_LoadAnimation(manager, actor, animationId, skipFrameGraphicsPreload, useAuxiliaryGraphicsBuffer, secondaryLayerPaletteLoadingEnabled) == 0) {
            UnitActorManager_SetAnimationPaused(manager, actor, 1);
            return 0;
        }
        if (actor->animationEntry == 0) return 1;
        if (actor->animationEntry->animation->animationId != animationId) {
            UnitActorManager_SetAnimationPaused(manager, actor, 1);
            return 0;
        }
        animationChanged = 1;
    }
    if (SpriteAnim_HasDirectionBankLayers(actor->animationEntry->animation, direction) == 0) direction = 0;
    if (actor->animationEntry != 0 && UnitActor_IsAnimationDirectionCompatible(actor, actor->animationEntry, direction) == 0) {
        UnitActor_ApplyAnimationDirection(actor, actor->animationEntry, direction, 0);
        SpriteAnim_SetFrame(actor->animationEntry->animation, 0);
        if (animationChanged != 0 || UnitActor_LoadAnimation(manager, actor, animationId, skipFrameGraphicsPreload, useAuxiliaryGraphicsBuffer, secondaryLayerPaletteLoadingEnabled) != 0) {
            if (actor->animationEntry == 0) return 1;
            UnitActorManager_SetAnimationPaused(manager, actor, 1);
            return 1;
        }
        return 0;
    }
    if (UnitActor_IsAnimationDirectionCompatible(actor, actor->animationEntry, actor->animationEntry->animation->displayDirection) == 0) {
        UnitActorManager_SetAnimationPaused(manager, actor, 1);
        return 0;
    }
    if (animationChanged != 0 || UnitActor_LoadAnimation(manager, actor, animationId, skipFrameGraphicsPreload, useAuxiliaryGraphicsBuffer, secondaryLayerPaletteLoadingEnabled) != 0) {
        if (actor->animationEntry == 0) return 1;
        if (animationId == 0xff) {
            actor->animationEntry = 0;
            return 1;
        }
        UnitActorManager_SetAnimationPaused(manager, actor, 0);
        if (UnitActor_IsAnimationDirectionCompatible(actor, actor->animationEntry, actor->animationEntry->animation->displayDirection) != 0) return 1;
        UnitActor_ApplyAnimationDirection(actor, actor->animationEntry, direction, 1);
        return 1;
    }
    if (actor->animationEntry == 0) return 0;
    UnitActorManager_SetAnimationPaused(manager, actor, 1);
    return 0;
}
