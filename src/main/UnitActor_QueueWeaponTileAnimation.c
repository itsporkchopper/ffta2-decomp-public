#include "types.h"
#include "unit_actor.h"

typedef struct WeaponTileAnimationContext {
    void *manager;
    void *actor;
    u16 weaponId;
    u8 targetTileX;
    u8 targetTileY;
} WeaponTileAnimationContext;

extern UnitActorCommand *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern void *Mem_AllocHeap5(u32);
extern void *UnitActor_GetUnit(void *);
extern u16 Unit_GetNthWeapon(void *, u32);
extern void UnitActor_RunWeaponTileAnimationTask(void *);

void UnitActor_QueueWeaponTileAnimation(void *manager, void *actor, u8 targetTileX, u8 targetTileY)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    WeaponTileAnimationContext *context;
    command->kind = UNIT_ACTOR_COMMAND_KIND_START_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = UnitActor_GetDirection(actor);
    command->task.callback = UnitActor_RunWeaponTileAnimationTask;
    context = command->task.context = Mem_AllocHeap5(0xc);
    context->manager = manager;
    context->actor = actor;
    context->weaponId = Unit_GetNthWeapon(UnitActor_GetUnit(actor), 0);
    context->targetTileX = targetTileX;
    context->targetTileY = targetTileY;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
}
