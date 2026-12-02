#include "types.h"
#include "unit_actor.h"

typedef struct PositionMoveContext {
    u16 destinationX;
    u16 destinationZ;
    s32 progressStep;
    s32 mode;
    void *actor;
} PositionMoveContext;

extern UnitActorCommand *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern PositionMoveContext *Mem_AllocHeap5(u32);
extern void UnitActor_RunPositionMoveTask(void);

void UnitActor_QueuePositionMove(void *manager, void *actor, u16 destinationX, u16 destinationZ, s32 duration, u8 mode)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    PositionMoveContext *context;
    float stepWithRoundingBias;
    command->kind = UNIT_ACTOR_COMMAND_KIND_START_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = UnitActor_GetDirection(actor);
    command->task.callback = UnitActor_RunPositionMoveTask;
    context = command->task.context = Mem_AllocHeap5(0x10);
    context->actor = actor;
    context->destinationX = destinationX;
    context->destinationZ = destinationZ;
    if (1.0f / (float)duration > 0) {
        stepWithRoundingBias = 0.5f + 4096.0f * (1.0f / (float)duration);
    } else {
        stepWithRoundingBias = 4096.0f * (1.0f / (float)duration) - 0.5f;
    }
    context->progressStep = (s32)stepWithRoundingBias;
    context->mode = mode;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
}
