#include "types.h"
typedef struct { u8 pad[0x10]; u8 kind; u8 facing; u16 flags; u16 animationId; } AnimationCommandAccess;
typedef struct { u8 pad[0xda]; u16 actorFlags; } ActorFlagsAccess;
extern u32 UnitActor_GetUnit(ActorFlagsAccess *);
extern u32 Unit_GetStateAnimationId(u32);
extern u32 UnitActor_GetAnimationIdOrNone(ActorFlagsAccess *);
extern u32 UnitActor_IsAnimationPaused(ActorFlagsAccess *);
extern void UnitActor_SetAnimationFrame(ActorFlagsAccess *, u32);
extern AnimationCommandAccess *UnitActor_EnqueueCommand(u32, ActorFlagsAccess *);
extern u8 UnitActor_GetDirection(ActorFlagsAccess *);
extern void UnitActor_ApplyUnitStateRenderFlags(ActorFlagsAccess *);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
void UnitActor_QueueStateAnimationTransition(u32 manager, ActorFlagsAccess *actor, u32 c, u32 d)
{
    u32 commandFlags;
    AnimationCommandAccess *command;
    if (c != 0) {
        u32 stateAnimationId = Unit_GetStateAnimationId(UnitActor_GetUnit(actor));
        if (d == 0 && stateAnimationId != UnitActor_GetAnimationIdOrNone(actor)) goto other;
        if (UnitActor_IsAnimationPaused(actor) != 0) {
            UnitActor_SetAnimationFrame(actor, 0);
            return;
        }
        command = UnitActor_EnqueueCommand(manager, actor);
        command->animationId = UnitActor_GetAnimationIdOrNone(actor);
        command->flags = 3;
        command->kind = 4;
        command->facing = UnitActor_GetDirection(actor);
        return;
    }
other:
    commandFlags = (c != 0 ? 2 : 0) | 5 | 0x800;
    commandFlags = (u16)commandFlags;
    UnitActor_ApplyUnitStateRenderFlags(actor);
    {
        u32 actorFlags = actor->actorFlags;
        if (actorFlags & 0x800) commandFlags = (u16)(commandFlags | 0x200);
        if (actorFlags & 0x1000) commandFlags = (u16)(commandFlags | 0x400);
        if (actorFlags & 0x400) commandFlags = (u16)(commandFlags | 2);
    }
    command = UnitActor_EnqueueCommand(manager, actor);
    command->animationId = Unit_GetStateAnimationId(UnitActor_GetUnit(actor));
    command->flags = commandFlags;
    command->kind = 0x10;
    command->facing = UnitActor_GetDirection(actor);
    command = UnitActor_EnqueueCommand(manager, actor);
    if (d != 0) {
        command->animationId = UnitActor_GetAnimationIdOrNone(actor);
    } else {
        command->animationId = Unit_GetStateAnimationId(UnitActor_GetUnit(actor));
    }
    command->flags = 1;
    command->kind = 2;
    command->facing = Unit_GetBattleSlotProperty(UnitActor_GetUnit(actor), 0x30);
}
