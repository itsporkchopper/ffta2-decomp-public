#include "types.h"
#include "unit_actor.h"

typedef struct ActorPositionTriple {
    u16 x, y, z;
} ActorPositionTriple;

typedef struct PairedFadeContext {
    void *manager;
    void *referenceActor;
    void *secondaryActor;
    ActorPositionTriple savedSecondaryPosition;
    u8 initialFacing;
    u8 finalFacing;
} PairedFadeContext;

extern UnitActorCommand *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern PairedFadeContext *Mem_AllocHeap5(u32);
extern void UnitActor_RunPairedFadeInTask(void);
extern void UnitActor_RunPairedFadeRelocationTask(void);

void UnitActor_QueuePairedFadeTransition(void *manager, void *referenceActor, void *secondaryActor, ActorPositionTriple *savedSecondaryPosition, u8 finalFacing, u8 initialFacing, s32 fadeIn)
{
    PairedFadeContext *context = Mem_AllocHeap5(0x14);
    UnitActorCommand *command;
    context->referenceActor = referenceActor;
    context->secondaryActor = secondaryActor;
    context->manager = manager;
    if (savedSecondaryPosition != 0) {
        context->savedSecondaryPosition = *savedSecondaryPosition;
    }
    context->finalFacing = finalFacing;
    context->initialFacing = initialFacing;
    command = UnitActor_EnqueueCommand(manager, secondaryActor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_START_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = UnitActor_GetDirection(secondaryActor);
    command->task.callback = fadeIn ? (void *)UnitActor_RunPairedFadeInTask : (void *)UnitActor_RunPairedFadeRelocationTask;
    command->task.context = context;
    command = UnitActor_EnqueueCommand(manager, secondaryActor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
}
