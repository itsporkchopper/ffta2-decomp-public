#include "types.h"
#include "unit_actor.h"

typedef struct AnimationSwitchContext {
    void *manager;
    UnitActor *actor;
    u8 pad[4];
    s32 scaleRestoreReady;
    s32 switchTaskComplete;
} AnimationSwitchContext;

typedef struct TaskYieldAccess {
    u8 pad[8];
    AnimationSwitchContext *context;
    void (*yield)(s32);
} TaskYieldAccess;

typedef struct TaskDataAccess {
    u8 pad[8];
    AnimationSwitchContext *context;
} TaskDataAccess;

extern TaskDataAccess *Task_Create(s32, void *, s32, s32);
extern void UnitActor_RunTintedAnimationSwitchTask(void);
extern s32 Rand_NextU16(void);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);

void UnitActor_RunStretchingAnimationSwitchTask(TaskYieldAccess *self)
{
    AnimationSwitchContext *context = self->context;
    s32 verticalScaleBase = 0x1000;
    s32 randomValue;
    if ((context->actor->flags & 0x100) != 0) {
        TaskDataAccess *switchTask;
        context->actor->unk_f4 |= 0x10;
        switchTask = Task_Create(5, UnitActor_RunTintedAnimationSwitchTask, verticalScaleBase, 0xa9);
        switchTask->context = self->context;
    b1:
        verticalScaleBase += (0x1800 - verticalScaleBase) / 6;
        context->actor->scale0 = 0x1000;
        randomValue = Rand_NextU16();
        context->actor->scale1 = verticalScaleBase + randomValue % 0x400;
        self->yield(1);
        if (context->scaleRestoreReady == 0) goto b1;
    b3:
        verticalScaleBase += (0x1000 - verticalScaleBase) / 6;
        if (verticalScaleBase > 0x1066) {
            context->actor->scale0 = 0x1000;
            context->actor->scale1 = verticalScaleBase;
            self->yield(1);
            goto b3;
        }
        context->actor->scale0 = 0x1000;
        context->actor->scale1 = 0x1000;
    w4:
        if (context->switchTaskComplete == 0) {
            self->yield(1);
            goto w4;
        }
        context->actor->unk_f4 &= ~0x10;
    }
    context->actor->commandHead->flags = 0;
    context->actor->commandHead = List_Remove(context->actor->commandHead, context->actor->commandHead);
    Mem_Free(context);
}
