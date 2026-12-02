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
extern u16 Rand_NextU16(void);
extern s32 abs(s32);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);

void UnitActor_RunShrinkingAnimationSwitchTask(TaskYieldAccess *self)
{
    AnimationSwitchContext *context = self->context;
    s32 verticalScaleBase = 0x1000;
    s32 i;
    s32 randomValue;
    if ((context->actor->flags & 0x100) == 0) {
        TaskDataAccess *switchTask;
        context->actor->unk_f4 |= 0x10;
        switchTask = Task_Create(5, UnitActor_RunTintedAnimationSwitchTask, verticalScaleBase, 0xa9);
        switchTask->context = self->context;
        i = 0;
        goto c1;
    b1:
        verticalScaleBase += (0x800 - verticalScaleBase) / 32;
        context->actor->scale0 = 0x1000;
        randomValue = Rand_NextU16();
        context->actor->scale1 = verticalScaleBase + randomValue % abs(0x800 - verticalScaleBase);
        self->yield(1);
        i++;
    c1:
        if (i < 0x10) goto b1;
    b2:
        verticalScaleBase += (0x400 - verticalScaleBase) / 32;
        context->actor->scale0 = 0x1000;
        randomValue = Rand_NextU16();
        context->actor->scale1 = verticalScaleBase + randomValue % abs(0x400 - verticalScaleBase);
        if (context->scaleRestoreReady == 0) {
            self->yield(1);
            goto b2;
        }
    b3:
        verticalScaleBase += (0x1000 - verticalScaleBase) / 6;
        if (verticalScaleBase < 0xf33) {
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
