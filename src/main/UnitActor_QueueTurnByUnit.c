#include "types.h"
#include "unit_actor.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern u32 Unit_ResolveSpriteResource(u32 unit, s32 overrideFlag11);
extern s32 SpriteAnim_ResourceDisablesDirectionFlips(s32 resourceId);
extern s32 UnitActor_GetDirection(u8 *actor);
extern u16 UnitActor_GetAnimationIdOrNone(u8 *actor);
extern s32 UnitActor_IsAnimationPaused(u8 *actor);
extern s32 UnitActor_IsAnimationLooping(u8 *actor);
extern UnitActorCommand *UnitActor_EnqueueCommand(u8 *actorManager, u8 *actor);
extern s32 Direction_FindCycleIndex(s32 a, s32 b, s32 c);
extern s32 abs(s32 x);
extern s32 Direction_WrapCycleIndex(s32 n);
extern const u8 gDirectionCycle[];

s32 UnitActor_QueueTurnByUnit(s32 unit, s32 facing, u16 delaySteps)
{
    u8 *unitActor;
    UnitActorCommand *command;
    u16 animationId;
    s32 animationPaused;
    s32 animationLooping;
    s32 p;
    s32 last;
    s32 step;
    s32 q;

    unitActor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
    if (unitActor == 0) return 0;
    if (SpriteAnim_ResourceDisablesDirectionFlips(Unit_ResolveSpriteResource(unit, 0)) != 0) return 0;
    if (facing == UnitActor_GetDirection(unitActor)) return 0;
    animationId = UnitActor_GetAnimationIdOrNone(unitActor);
    command = ((UnitActor *)unitActor)->commandHead;
    if (command == 0) {
        animationPaused = UnitActor_IsAnimationPaused(unitActor);
        animationLooping = UnitActor_IsAnimationLooping(unitActor);
    } else {
        goto c1;
    b1:
        command = command->next;
    c1:
        if (command->next != 0) goto b1;
        for (;;) {
            if (command == 0) {
                animationPaused = UnitActor_IsAnimationPaused(unitActor);
                animationLooping = UnitActor_IsAnimationLooping(unitActor);
                break;
            }
            if (command->kind == UNIT_ACTOR_COMMAND_KIND_SWITCH_ANIMATION || command->kind == UNIT_ACTOR_COMMAND_KIND_PAUSE_AT_FIRST_FRAME) {
                u16 commandFlags = command->flags;
                animationId = command->animation.animationId;
                animationPaused = (commandFlags & UNIT_ACTOR_COMMAND_FLAG_PAUSED) != 0;
                animationLooping = (commandFlags & UNIT_ACTOR_COMMAND_FLAG_LOOPING) != 0;
                break;
            }
            command = command->prev;
        }
    }
    if (delaySteps == 0) {
        command = UnitActor_EnqueueCommand(Battle_GetContext() + 0x1b8 + 0x9c00, unitActor);
        command->kind = UNIT_ACTOR_COMMAND_KIND_SWITCH_ANIMATION;
        command->animation.animationId = animationId;
        command->flags = (u8)((animationPaused ? UNIT_ACTOR_COMMAND_FLAG_PAUSED : 0) | UNIT_ACTOR_COMMAND_FLAG_IN_USE | (animationLooping ? UNIT_ACTOR_COMMAND_FLAG_LOOPING : 0));
        command->facing = facing;
    } else {
        p = Direction_FindCycleIndex(0, UnitActor_GetDirection(unitActor), 1);
        last = Direction_FindCycleIndex(p, facing, 1);
        q = Direction_FindCycleIndex(p, facing, -1);
        step = abs(last - p);
        if (step < abs(q - p)) {
            step = 1;
        } else {
            step = -1;
            last = q;
        }
        q = p + step;
        for (;;) {
            command = UnitActor_EnqueueCommand(Battle_GetContext() + 0x1b8 + 0x9c00, unitActor);
            command->kind = UNIT_ACTOR_COMMAND_KIND_SWITCH_ANIMATION;
            command->animation.animationId = animationId;
            command->flags = (u8)((animationPaused ? UNIT_ACTOR_COMMAND_FLAG_PAUSED : 0) | UNIT_ACTOR_COMMAND_FLAG_IN_USE | (animationLooping == 0 ? 0 : UNIT_ACTOR_COMMAND_FLAG_LOOPING));
            command->facing = gDirectionCycle[Direction_WrapCycleIndex(q)];
            if (q == last) break;
            command = UnitActor_EnqueueCommand(Battle_GetContext() + 0x1b8 + 0x9c00, unitActor);
            command->kind = UNIT_ACTOR_COMMAND_KIND_DELAY;
            command->delay.remainingSteps = delaySteps;
            command->flags = (u8)((animationPaused ? UNIT_ACTOR_COMMAND_FLAG_PAUSED : 0) | UNIT_ACTOR_COMMAND_FLAG_IN_USE | (animationLooping ? UNIT_ACTOR_COMMAND_FLAG_LOOPING : 0));
            q += step;
        }
    }
    return 1;
}
