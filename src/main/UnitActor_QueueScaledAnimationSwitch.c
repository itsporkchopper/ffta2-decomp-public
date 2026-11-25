#include "types.h"

typedef struct TaskCommandAccess {
    u8 pad[0x10];
    u8 kind;
    u8 facing;
    u16 flags;
    void *callback;
    void *context;
} TaskCommandAccess;

typedef struct AnimationSwitchContext {
    void *manager;
    void *actor;
    s32 f8;
    s32 scaleRestoreReady;
    s32 switchTaskComplete;
    s32 f14;
} AnimationSwitchContext;

extern TaskCommandAccess *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern AnimationSwitchContext *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, s32);
extern void UnitActor_RunShrinkingAnimationSwitchTask(void);
extern void UnitActor_RunStretchingAnimationSwitchTask(void);

void UnitActor_QueueScaledAnimationSwitch(void *manager, void *actor, s32 c, s32 d)
{
    AnimationSwitchContext *context;
    TaskCommandAccess *command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 6;
    command->flags = 1;
    command->facing = UnitActor_GetDirection(actor);
    command->callback = c ? (void *)UnitActor_RunShrinkingAnimationSwitchTask : (void *)UnitActor_RunStretchingAnimationSwitchTask;
    context = command->context = Mem_AllocHeap5(0x20);
    MI_CpuFill8(context, 0, 0x20);
    context->actor = actor;
    context->manager = manager;
    context->switchTaskComplete = 0;
    context->f14 = c;
    context->scaleRestoreReady = 0;
    context->f8 = d;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 7;
    command->flags = 1;
}
