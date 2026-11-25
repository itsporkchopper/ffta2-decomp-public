#include "types.h"

typedef struct TaskCommandAccess {
    u8 pad[0x10];
    u8 kind;
    u8 facing;
    u16 flags;
    void *callback;
    void *context;
} TaskCommandAccess;

typedef struct DisplacementContext {
    void *manager;
    void *actor;
    u8 targetTileX;
    u8 targetTileY;
    s16 fa;
    u32 callbackAddress;
    u32 callbackContextAddress;
} DisplacementContext;

extern TaskCommandAccess *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern void *Mem_AllocHeap5(u32);
extern void UnitActor_RunDisplacementTask(void);

void UnitActor_QueueDisplacement(void *manager, void *actor, u8 targetTileX, u8 targetTileY, s16 e, u32 callbackAddress, u32 callbackContextAddress)
{
    TaskCommandAccess *command = UnitActor_EnqueueCommand(manager, actor);
    DisplacementContext *context;
    command->kind = 6;
    command->flags = 1;
    command->facing = UnitActor_GetDirection(actor);
    command->callback = UnitActor_RunDisplacementTask;
    context = command->context = Mem_AllocHeap5(0x14);
    context->actor = actor;
    context->manager = manager;
    context->targetTileX = targetTileX;
    context->targetTileY = targetTileY;
    context->actor = actor;
    context->fa = e;
    context->callbackAddress = callbackAddress;
    context->callbackContextAddress = callbackContextAddress;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 7;
    command->flags = 1;
}
