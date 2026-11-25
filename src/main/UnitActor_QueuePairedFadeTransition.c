#include "types.h"

typedef struct TaskCommandAccess {
    u8 pad[0x10];
    u8 kind;
    u8 facing;
    u16 flags;
    void *callback;
    void *context;
} TaskCommandAccess;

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

extern TaskCommandAccess *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern PairedFadeContext *Mem_AllocHeap5(u32);
extern void UnitActor_RunPairedFadeInTask(void);
extern void UnitActor_RunPairedFadeRelocationTask(void);

void UnitActor_QueuePairedFadeTransition(void *manager, void *referenceActor, void *secondaryActor, ActorPositionTriple *savedSecondaryPosition, u8 finalFacing, u8 initialFacing, s32 fadeIn)
{
    PairedFadeContext *context = Mem_AllocHeap5(0x14);
    TaskCommandAccess *command;
    context->referenceActor = referenceActor;
    context->secondaryActor = secondaryActor;
    context->manager = manager;
    if (savedSecondaryPosition != 0) {
        context->savedSecondaryPosition = *savedSecondaryPosition;
    }
    context->finalFacing = finalFacing;
    context->initialFacing = initialFacing;
    command = UnitActor_EnqueueCommand(manager, secondaryActor);
    command->kind = 6;
    command->flags = 1;
    command->facing = UnitActor_GetDirection(secondaryActor);
    command->callback = fadeIn ? (void *)UnitActor_RunPairedFadeInTask : (void *)UnitActor_RunPairedFadeRelocationTask;
    command->context = context;
    command = UnitActor_EnqueueCommand(manager, secondaryActor);
    command->kind = 7;
    command->flags = 1;
}
