#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
typedef struct { u8 pad[8]; void *context; } UnitActorCommandTaskPrefixView;
extern u32 UnitActor_GetUnit(UnitActor *);
extern u32 Unit_GetProperty(u32, u32);
extern u32 UnitActor_GetAnimationIdOrNone(UnitActor *);
extern void UnitActor_ApplyAnimationControlFlags(u32, UnitActor *, u32);
extern u32 UnitActor_SwitchAnimation(u32, UnitActor *, u32, u32, u32, u32, u32);
extern u32 UnitActor_PollPaletteReady(u32, UnitActor *);
extern void UnitActor_UpdatePaletteOverride(UnitActor *);
extern u32 UnitActor_IsAnimationLooping(UnitActor *);
extern void UnitActorManager_SetAnimationLooping(u32, UnitActor *, u32);
extern u32 UnitActor_IsAnimationPaused(UnitActor *);
extern u32 UnitActor_IsAnimationFinished(UnitActor *);
extern u8 *Battle_GetContext(void);
extern u32 UnitActor_PruneAnimationCaches(u32, UnitActor *, u32);
extern void UnitActor_PreloadAnimation(u32, UnitActor *, u32, u32);
extern void UnitActorManager_SetAnimationPaused(u32, UnitActor *, u32);
extern void UnitActor_SetAnimationFrame(UnitActor *, u32);
extern UnitActorCommandTaskPrefixView *Task_Create(u32, void *, u32, u32);
extern u16 UnitActor_GetAnimationId(UnitActor *);
extern u8 UnitActor_GetDirection(UnitActor *);
extern void Sound_PlayBattleEffect(u32);
extern void Task_Pause(u32);
extern void Task_Resume(u32);
extern void UnitActor_SetPaletteUpdatesEnabled(UnitActor *, u32);
extern void UnitActor_ResetPaletteBuffer(UnitActor *);
extern void Palette_AddTint(u32, u32, u32, u32, u32);
extern void UnitActor_BindPaletteOverride(UnitActor *);
extern UnitActorCommand *List_Remove(UnitActorCommand *, UnitActorCommand *);
void UnitActor_ProcessCommandQueue(u32 manager, UnitActor *actor)
{
    UnitActorCommand *command;
    u32 currentAnimationId;
    Unit_GetProperty(UnitActor_GetUnit(actor), 8);
    command = actor->commandHead;
    goto cond;
body:
    switch (command->kind) {
    case UNIT_ACTOR_COMMAND_KIND_STATE_ANIMATION:
        currentAnimationId = UnitActor_GetAnimationIdOrNone(actor);
        if (currentAnimationId != command->animation.animationId) {
            command->kind = UNIT_ACTOR_COMMAND_KIND_SWITCH_ANIMATION;
        } else {
            UnitActor_ApplyAnimationControlFlags(manager, actor, command->flags);
            command->kind = UNIT_ACTOR_COMMAND_KIND_ANIMATION_SWITCHED;
        }
    case UNIT_ACTOR_COMMAND_KIND_SWITCH_ANIMATION:
        if (command->kind != UNIT_ACTOR_COMMAND_KIND_ANIMATION_SWITCHED) {
            u32 commandFlags = command->flags;
            u32 secondaryLayerPaletteLoadingEnabled, commandFlag0x80Set;
            secondaryLayerPaletteLoadingEnabled = (commandFlags & UNIT_ACTOR_COMMAND_FLAG_FORCE_LAYER_PALETTES) ? 1 : 0;
            commandFlag0x80Set = (commandFlags & UNIT_ACTOR_COMMAND_FLAG_0080) ? 1 : 0;
            if (UnitActor_SwitchAnimation(manager, actor, command->animation.animationId, command->facing, 0, commandFlag0x80Set, secondaryLayerPaletteLoadingEnabled) == 0) return;
            UnitActor_ApplyAnimationControlFlags(manager, actor, command->flags);
        }
    case UNIT_ACTOR_COMMAND_KIND_ANIMATION_SWITCHED:
        command->kind = UNIT_ACTOR_COMMAND_KIND_ANIMATION_SWITCHED;
        if ((command->flags & UNIT_ACTOR_COMMAND_FLAG_WAIT_PALETTE_READY) != 0 || command->kind == UNIT_ACTOR_COMMAND_KIND_PALETTE_OVERRIDE_UPDATE) {
            if (UnitActor_PollPaletteReady(manager, actor) == 0) return;
        }
        break;
    case UNIT_ACTOR_COMMAND_KIND_PALETTE_OVERRIDE_UPDATE:
        UnitActor_UpdatePaletteOverride(actor);
        break;
    case UNIT_ACTOR_COMMAND_KIND_WAIT_ANIMATION:
        if (UnitActor_IsAnimationLooping(actor) != 0) UnitActorManager_SetAnimationLooping(manager, actor, 0);
        if (UnitActor_IsAnimationPaused(actor) != 0) break;
        if (UnitActor_IsAnimationFinished(actor) != 0) break;
        return;
    case UNIT_ACTOR_COMMAND_KIND_ANIMATION_CACHE_CLEANUP:
        if (*(u32 *)(Battle_GetContext() + 0x3dd0) != 0) return;
        if (UnitActor_PruneAnimationCaches(manager, actor, command->animation.animationId) != 0) break;
        {
            u32 commandFlags = command->flags;
            u32 secondaryLayerPaletteLoadingEnabled, commandFlag0x80Set;
            secondaryLayerPaletteLoadingEnabled = (commandFlags & UNIT_ACTOR_COMMAND_FLAG_FORCE_LAYER_PALETTES) ? 1 : 0;
            commandFlag0x80Set = (commandFlags & UNIT_ACTOR_COMMAND_FLAG_0080) ? 1 : 0;
            if (UnitActor_SwitchAnimation(manager, actor, command->animation.animationId, command->facing, 0, commandFlag0x80Set, secondaryLayerPaletteLoadingEnabled) == 0) return;
        }
        UnitActor_ApplyAnimationControlFlags(manager, actor, command->flags);
        return;
    case UNIT_ACTOR_COMMAND_KIND_WAIT_SPRITE_LOADS:
        if (*(u32 *)(Battle_GetContext() + 0x3dd0) == 0) break;
        return;
    case UNIT_ACTOR_COMMAND_KIND_PRELOAD_ANIMATION:
        UnitActor_PreloadAnimation(manager, actor, command->animation.animationId, 0);
        break;
    case UNIT_ACTOR_COMMAND_KIND_PAUSE_AT_FIRST_FRAME:
        if (actor->animationEntry == 0) return;
        if (UnitActor_IsAnimationFinished(actor) == 0) {
            u32 paused = UnitActor_IsAnimationPaused(actor);
            u32 commandFlags = command->flags;
            if (paused == 0) {
                if ((commandFlags & UNIT_ACTOR_COMMAND_FLAG_PAUSED) != 0) {
                    if (actor->animationEntry->animation->layers[0].currentCommandIndex != 0) return;
                    UnitActorManager_SetAnimationPaused(manager, actor, 1);
                }
            } else {
                if ((commandFlags & UNIT_ACTOR_COMMAND_FLAG_PAUSED) == 0) {
                    UnitActorManager_SetAnimationPaused(manager, actor, 0);
                    return;
                }
            }
        }
        UnitActor_SetAnimationFrame(actor, 0);
        UnitActorManager_SetAnimationPaused(manager, actor, 1);
        break;
    case UNIT_ACTOR_COMMAND_KIND_DELAY: {
        s32 remainingDelay = command->delay.remainingSteps - 1;
        if (remainingDelay > 0) {
            command->delay.remainingSteps = remainingDelay;
            return;
        }
        command->delay.remainingSteps = 0;
        break;
    }
    case UNIT_ACTOR_COMMAND_KIND_START_TASK: {
        UnitActorCommandTaskPrefixView *task = Task_Create(5, command->task.callback, 0x1000, 0xa9);
        task->context = command->task.context;
        break;
    }
    case UNIT_ACTOR_COMMAND_KIND_WAIT_TASK:
        return;
    case UNIT_ACTOR_COMMAND_KIND_SET_ACTOR_FLAG_100: {
        u32 actorFlag0x100Set = (actor->flags & 0x100) != 0;
        u32 requestedFlag0x100Set = command->actorFlag.set;
        if (requestedFlag0x100Set != 0 && actorFlag0x100Set) break;
        if (requestedFlag0x100Set == 0 && !actorFlag0x100Set) break;
        actor->flags &= ~0x100;
        actor->flags |= (command->actorFlag.set != 0) ? 0x100 : 0;
        command->kind = UNIT_ACTOR_COMMAND_KIND_SWITCH_ANIMATION;
        command->animation.animationId = UnitActor_GetAnimationId(actor);
        command->facing = UnitActor_GetDirection(actor);
        command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
        command->flags |= (UnitActor_IsAnimationLooping(actor) != 0) ? UNIT_ACTOR_COMMAND_FLAG_LOOPING : 0;
        command->flags |= (UnitActor_IsAnimationPaused(actor) != 0) ? UNIT_ACTOR_COMMAND_FLAG_PAUSED : 0;
        return;
    }
    case UNIT_ACTOR_COMMAND_KIND_SOUND_EFFECT:
        if (command->soundEffect.delaySteps != 0) {
            command->soundEffect.delaySteps = command->soundEffect.delaySteps - 1;
            return;
        }
        Sound_PlayBattleEffect(command->soundEffect.soundEffectId);
        break;
    case UNIT_ACTOR_COMMAND_KIND_BATTLE_TASK_PAUSE:
        if (command->battleTaskPause.pause != 0) {
            Task_Pause(*(u32 *)(Battle_GetContext() + 0xc90c));
        } else {
            Task_Resume(*(u32 *)(Battle_GetContext() + 0xc90c));
        }
        break;
    case UNIT_ACTOR_COMMAND_KIND_PALETTE_UPDATES_ENABLED:
        UnitActor_SetPaletteUpdatesEnabled(actor, command->paletteUpdates.enabled);
        break;
    case UNIT_ACTOR_COMMAND_KIND_PALETTE_TINT: {
        u32 colorCount = (u16)(actor->paletteByteCount >> 1);
        if (colorCount != 0) {
            UnitActor_ResetPaletteBuffer(actor);
            Palette_AddTint(actor->paletteBuffer, actor->paletteBuffer, command->tint.color, command->tint.strength >> 12, colorCount);
            UnitActor_BindPaletteOverride(actor);
        }
        if (command->tint.step == 0) break;
        if (command->tint.strength <= 0) break;
        command->tint.strength = command->tint.strength - command->tint.step;
        if (command->tint.strength < 0) command->tint.strength = 0;
        return;
    }
    default:
        return;
    }
    actor->commandHead = List_Remove(actor->commandHead, command);
    command->flags = 0;
    command = actor->commandHead;
cond:
    if (command != 0) goto body;
}
