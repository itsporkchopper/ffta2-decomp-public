#include "types.h"
#include "unit_actor.h"

typedef struct FadeContext {
    void *actor;
    s32 stepCount;
} FadeContext;

extern UnitActorCommand *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern FadeContext *Mem_AllocHeap5(u32);
extern void UnitActor_RunFadeOutTask(void);
extern void UnitActor_RunFadeInTask(void);

void UnitActor_QueueFade(void *manager, void *actor, s32 stepCount, s32 fadeOut)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    FadeContext *fadeContext;
    command->kind = UNIT_ACTOR_COMMAND_KIND_START_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = UnitActor_GetDirection(actor);
    command->task.callback = fadeOut ? (void *)UnitActor_RunFadeOutTask : (void *)UnitActor_RunFadeInTask;
    fadeContext = command->task.context = Mem_AllocHeap5(8);
    fadeContext->actor = actor;
    fadeContext->stepCount = stepCount;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
}
