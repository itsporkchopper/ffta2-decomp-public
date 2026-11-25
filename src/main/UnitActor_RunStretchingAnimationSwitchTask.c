#include "types.h"

typedef struct CommandFlagsAccess {
    u8 pad[0x12];
    u16 flags;
} CommandFlagsAccess;


typedef struct AnimationSwitchContext {
    void *manager;
    struct ActorScaleAccess *actor;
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

typedef struct ActorScaleAccess {
    u8 pad[0x4c];
    s32 scaleX;
    s32 scaleY;
    u8 pad2[0xc4 - 0x54];
    CommandFlagsAccess *commandHead;
    u8 pad3[0xda - 0xc8];
    u16 actorFlags;
    u8 pad4[0xf4 - 0xdc];
    u8 ff4;
} ActorScaleAccess;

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
    if ((context->actor->actorFlags & 0x100) != 0) {
        TaskDataAccess *switchTask;
        context->actor->ff4 |= 0x10;
        switchTask = Task_Create(5, UnitActor_RunTintedAnimationSwitchTask, verticalScaleBase, 0xa9);
        switchTask->context = self->context;
    b1:
        verticalScaleBase += (0x1800 - verticalScaleBase) / 6;
        context->actor->scaleX = 0x1000;
        randomValue = Rand_NextU16();
        context->actor->scaleY = verticalScaleBase + randomValue % 0x400;
        self->yield(1);
        if (context->scaleRestoreReady == 0) goto b1;
    b3:
        verticalScaleBase += (0x1000 - verticalScaleBase) / 6;
        if (verticalScaleBase > 0x1066) {
            context->actor->scaleX = 0x1000;
            context->actor->scaleY = verticalScaleBase;
            self->yield(1);
            goto b3;
        }
        context->actor->scaleX = 0x1000;
        context->actor->scaleY = 0x1000;
    w4:
        if (context->switchTaskComplete == 0) {
            self->yield(1);
            goto w4;
        }
        context->actor->ff4 &= ~0x10;
    }
    context->actor->commandHead->flags = 0;
    context->actor->commandHead = List_Remove(context->actor->commandHead, context->actor->commandHead);
    Mem_Free(context);
}
