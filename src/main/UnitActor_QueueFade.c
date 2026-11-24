#include "types.h"

typedef struct T {
    u8 pad[0x10];
    u8 kind;
    u8 facing;
    u16 flags;
    void *callback;
    void *context;
} T;

typedef struct A {
    void *actor;
    s32 stepCount;
} A;

extern T *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern A *Mem_AllocHeap5(u32);
extern void UnitActor_RunFadeOutTask(void);
extern void UnitActor_RunFadeInTask(void);

void UnitActor_QueueFade(void *manager, void *actor, s32 stepCount, s32 fadeOut)
{
    T *command = UnitActor_EnqueueCommand(manager, actor);
    A *fadeContext;
    command->kind = 6;
    command->flags = 1;
    command->facing = UnitActor_GetDirection(actor);
    command->callback = fadeOut ? (void *)UnitActor_RunFadeOutTask : (void *)UnitActor_RunFadeInTask;
    fadeContext = command->context = Mem_AllocHeap5(8);
    fadeContext->actor = actor;
    fadeContext->stepCount = stepCount;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 7;
    command->flags = 1;
}
