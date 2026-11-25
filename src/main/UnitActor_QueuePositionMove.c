#include "types.h"

typedef struct TaskCommandAccess {
    u8 pad[0x10];
    u8 kind;
    u8 facing;
    u16 flags;
    void *callback;
    void *context;
} TaskCommandAccess;

typedef struct PositionMoveContext {
    u16 destinationX;
    u16 destinationZ;
    s32 progressStep;
    s32 f8;
    void *actor;
} PositionMoveContext;

extern TaskCommandAccess *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern PositionMoveContext *Mem_AllocHeap5(u32);
extern void UnitActor_RunPositionMoveTask(void);

void UnitActor_QueuePositionMove(void *manager, void *actor, u16 destinationX, u16 destinationZ, s32 duration, u8 f)
{
    TaskCommandAccess *command = UnitActor_EnqueueCommand(manager, actor);
    PositionMoveContext *context;
    float stepWithRoundingBias;
    command->kind = 6;
    command->flags = 1;
    command->facing = UnitActor_GetDirection(actor);
    command->callback = UnitActor_RunPositionMoveTask;
    context = command->context = Mem_AllocHeap5(0x10);
    context->actor = actor;
    context->destinationX = destinationX;
    context->destinationZ = destinationZ;
    if (1.0f / (float)duration > 0) {
        stepWithRoundingBias = 0.5f + 4096.0f * (1.0f / (float)duration);
    } else {
        stepWithRoundingBias = 4096.0f * (1.0f / (float)duration) - 0.5f;
    }
    context->progressStep = (s32)stepWithRoundingBias;
    context->f8 = f;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 7;
    command->flags = 1;
}
