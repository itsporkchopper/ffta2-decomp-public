#include "types.h"
#include "unit_actor.h"

typedef struct DisplacementContext {
    void *manager;
    void *actor;
    u8 targetTileX;
    u8 targetTileY;
    s16 indicatorValue;
    u32 callbackAddress;
    u32 callbackContextAddress;
} DisplacementContext;

extern UnitActorCommand *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern void *Mem_AllocHeap5(u32);
extern void UnitActor_RunDisplacementTask(void);

void UnitActor_QueueDisplacement(void *manager, void *actor, u8 targetTileX, u8 targetTileY, s16 e, u32 callbackAddress, u32 callbackContextAddress)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    DisplacementContext *context;
    command->kind = UNIT_ACTOR_COMMAND_KIND_START_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = UnitActor_GetDirection(actor);
    command->task.callback = UnitActor_RunDisplacementTask;
    context = command->task.context = Mem_AllocHeap5(0x14);
    context->actor = actor;
    context->manager = manager;
    context->targetTileX = targetTileX;
    context->targetTileY = targetTileY;
    context->actor = actor;
    context->indicatorValue = e;
    context->callbackAddress = callbackAddress;
    context->callbackContextAddress = callbackContextAddress;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
}
