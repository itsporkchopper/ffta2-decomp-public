#include "types.h"

typedef struct F10 {
    u8 pad[0x14a];
    u16 h14a;
} F10X;

typedef struct AnimationCacheEntryAccess {
    u8 p0[0x10];
    u8 *f10;
} AnimationCacheEntryAccess;

typedef struct ActorAnimationAccess {
    u8 pad[0x74];
    AnimationCacheEntryAccess *animationEntry;
} ActorAnimationAccess;

extern s32 UnitActor_GetDirection(ActorAnimationAccess *b);
extern s32 UnitActor_LoadAnimation(void *a, ActorAnimationAccess *b, s32 c, s32 e, s32 f, s32 g);
extern void UnitActorManager_SetAnimationPaused(void *a, ActorAnimationAccess *b, s32 x);
extern s32 SpriteAnim_HasDirectionBankLayers(void *p, s32 d);
extern void UnitActor_ApplyAnimationDirection(ActorAnimationAccess *b, AnimationCacheEntryAccess *s, s32 d, s32 x);
extern s32 UnitActor_IsAnimationDirectionCompatible(ActorAnimationAccess *b, AnimationCacheEntryAccess *s, s32 d);
extern void SpriteAnim_SetFrame(void *p, s32 x);

#define H4A(s) (*(u16 *)((s)->f10 + 0x14a))
#define B142(s) ((s)->f10[0x142])

s32 UnitActor_SwitchAnimation(void *manager, ActorAnimationAccess *actor, s32 animationId, s32 direction, s32 e, s32 f, s32 g)
{
    s32 animationChanged = 0;
    if (direction == 0xff) direction = UnitActor_GetDirection(actor);
    if (actor->animationEntry == 0) {
        if (animationId == 0xff) return 1;
        if (UnitActor_LoadAnimation(manager, actor, animationId, e, f, g) != 0) {
            if (actor->animationEntry == 0) return 1;
            UnitActorManager_SetAnimationPaused(manager, actor, 0);
            if (SpriteAnim_HasDirectionBankLayers(actor->animationEntry->f10, direction) == 0) direction = 0;
            UnitActor_ApplyAnimationDirection(actor, actor->animationEntry, direction, 1);
            return 1;
        }
        return 0;
    }
    if (H4A(actor->animationEntry) != animationId) {
        if (UnitActor_LoadAnimation(manager, actor, animationId, e, f, g) == 0) {
            UnitActorManager_SetAnimationPaused(manager, actor, 1);
            return 0;
        }
        if (actor->animationEntry == 0) return 1;
        if (H4A(actor->animationEntry) != animationId) {
            UnitActorManager_SetAnimationPaused(manager, actor, 1);
            return 0;
        }
        animationChanged = 1;
    }
    if (SpriteAnim_HasDirectionBankLayers(actor->animationEntry->f10, direction) == 0) direction = 0;
    if (actor->animationEntry != 0 && UnitActor_IsAnimationDirectionCompatible(actor, actor->animationEntry, direction) == 0) {
        UnitActor_ApplyAnimationDirection(actor, actor->animationEntry, direction, 0);
        SpriteAnim_SetFrame(actor->animationEntry->f10, 0);
        if (animationChanged != 0 || UnitActor_LoadAnimation(manager, actor, animationId, e, f, g) != 0) {
            if (actor->animationEntry == 0) return 1;
            UnitActorManager_SetAnimationPaused(manager, actor, 1);
            return 1;
        }
        return 0;
    }
    if (UnitActor_IsAnimationDirectionCompatible(actor, actor->animationEntry, B142(actor->animationEntry)) == 0) {
        UnitActorManager_SetAnimationPaused(manager, actor, 1);
        return 0;
    }
    if (animationChanged != 0 || UnitActor_LoadAnimation(manager, actor, animationId, e, f, g) != 0) {
        if (actor->animationEntry == 0) return 1;
        if (animationId == 0xff) {
            actor->animationEntry = 0;
            return 1;
        }
        UnitActorManager_SetAnimationPaused(manager, actor, 0);
        if (UnitActor_IsAnimationDirectionCompatible(actor, actor->animationEntry, B142(actor->animationEntry)) != 0) return 1;
        UnitActor_ApplyAnimationDirection(actor, actor->animationEntry, direction, 1);
        return 1;
    }
    if (actor->animationEntry == 0) return 0;
    UnitActorManager_SetAnimationPaused(manager, actor, 1);
    return 0;
}
