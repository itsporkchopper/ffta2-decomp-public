#include "types.h"
#include "unit_actor.h"

typedef struct AnimationSwitchContext {
    void *manager;
    void *actor;
    s32 f8;
    s32 scaleRestoreReady;
    s32 switchTaskComplete;
    s32 shrinking;
} AnimationSwitchContext;

extern UnitActorCommand *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern AnimationSwitchContext *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, s32);
extern void UnitActor_RunShrinkingAnimationSwitchTask(void);
extern void UnitActor_RunStretchingAnimationSwitchTask(void);

void UnitActor_QueueScaledAnimationSwitch(void *manager, void *actor, s32 shrinking, s32 d)
{
    AnimationSwitchContext *context;
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_START_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->facing = UnitActor_GetDirection(actor);
    command->task.callback = shrinking ? (void *)UnitActor_RunShrinkingAnimationSwitchTask : (void *)UnitActor_RunStretchingAnimationSwitchTask;
    context = command->task.context = Mem_AllocHeap5(0x20);
    MI_CpuFill8(context, 0, 0x20);
    context->actor = actor;
    context->manager = manager;
    context->switchTaskComplete = 0;
    context->shrinking = shrinking;
    context->scaleRestoreReady = 0;
    context->f8 = d;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_WAIT_TASK;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
}
