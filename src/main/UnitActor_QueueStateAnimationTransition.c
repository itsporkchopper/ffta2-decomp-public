#include "types.h"
#include "unit_actor.h"
extern u32 UnitActor_GetUnit(UnitActor *);
extern u32 Unit_GetStateAnimationId(u32);
extern u32 UnitActor_GetAnimationIdOrNone(UnitActor *);
extern u32 UnitActor_IsAnimationPaused(UnitActor *);
extern void UnitActor_SetAnimationFrame(UnitActor *actor, s32 commandIndex);
extern UnitActorCommand *UnitActor_EnqueueCommand(u32, UnitActor *);
extern u8 UnitActor_GetDirection(UnitActor *);
extern void UnitActor_ApplyUnitStateRenderFlags(UnitActor *);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
void UnitActor_QueueStateAnimationTransition(u32 manager, UnitActor *actor, u32 pauseAtFirstFrame, u32 useCurrentAnimationId)
{
    u32 commandFlags;
    UnitActorCommand *command;
    if (pauseAtFirstFrame != 0) {
        u32 stateAnimationId = Unit_GetStateAnimationId(UnitActor_GetUnit(actor));
        if (useCurrentAnimationId == 0 && stateAnimationId != UnitActor_GetAnimationIdOrNone(actor)) goto other;
        if (UnitActor_IsAnimationPaused(actor) != 0) {
            UnitActor_SetAnimationFrame(actor, 0);
            return;
        }
        command = UnitActor_EnqueueCommand(manager, actor);
        command->animation.animationId = UnitActor_GetAnimationIdOrNone(actor);
        command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE | UNIT_ACTOR_COMMAND_FLAG_PAUSED;
        command->kind = UNIT_ACTOR_COMMAND_KIND_PAUSE_AT_FIRST_FRAME;
        command->facing = UnitActor_GetDirection(actor);
        return;
    }
other:
    commandFlags = (pauseAtFirstFrame != 0 ? UNIT_ACTOR_COMMAND_FLAG_PAUSED : 0) | (UNIT_ACTOR_COMMAND_FLAG_IN_USE | UNIT_ACTOR_COMMAND_FLAG_LOOPING) | UNIT_ACTOR_COMMAND_FLAG_REBUILD_PALETTE;
    commandFlags = (u16)commandFlags;
    UnitActor_ApplyUnitStateRenderFlags(actor);
    {
        u32 actorFlags = actor->flags;
        if (actorFlags & 0x800) commandFlags = (u16)(commandFlags | UNIT_ACTOR_COMMAND_FLAG_DOUBLE_ANIMATION_STEP);
        if (actorFlags & 0x1000) commandFlags = (u16)(commandFlags | UNIT_ACTOR_COMMAND_FLAG_ALTERNATE_FRAME_ANIMATION_STEP);
        if (actorFlags & 0x400) commandFlags = (u16)(commandFlags | UNIT_ACTOR_COMMAND_FLAG_PAUSED);
    }
    command = UnitActor_EnqueueCommand(manager, actor);
    command->animation.animationId = Unit_GetStateAnimationId(UnitActor_GetUnit(actor));
    command->flags = commandFlags;
    command->kind = UNIT_ACTOR_COMMAND_KIND_STATE_ANIMATION;
    command->facing = UnitActor_GetDirection(actor);
    command = UnitActor_EnqueueCommand(manager, actor);
    if (useCurrentAnimationId != 0) {
        command->animation.animationId = UnitActor_GetAnimationIdOrNone(actor);
    } else {
        command->animation.animationId = Unit_GetStateAnimationId(UnitActor_GetUnit(actor));
    }
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->kind = UNIT_ACTOR_COMMAND_KIND_ANIMATION_CACHE_CLEANUP;
    command->facing = Unit_GetBattleSlotProperty(UnitActor_GetUnit(actor), 0x30);
}
