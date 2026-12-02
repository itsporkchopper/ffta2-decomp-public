#include "types.h"
#include "unit_actor.h"

typedef struct AnimationSwitchContext {
    void *manager;
    UnitActor *actor;
    u8 pad[4];
    s32 scaleRestoreReady;
    s32 switchTaskComplete;
    s32 shrinking;
    s32 fadeOutReady;
    s32 fadeInComplete;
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

extern void UnitActor_SetPivot(UnitActor *, s32, s32);
extern TaskDataAccess *Task_Create(s32, void *, s32, s32);
extern void UnitActor_RunAnimationSwitchFadeTask(void);
extern void UnitActor_ApplyPaletteWhiteTint(UnitActor *, s32);
extern u8 UnitActor_GetDirection(UnitActor *);
extern void UnitActor_SetTextureUploadOnReuseSuppressed(UnitActor *, s32);
extern s32 UnitActor_SwitchAnimation(void *, UnitActor *, s32, u8, s32, s32, s32);
extern void UnitActor_ApplyAnimationControlFlags(void *, UnitActor *, s32);
extern void UnitActor_PreparePaletteBuffer(void *, UnitActor *);
extern s32 UnitActor_PreparePaletteSource(void *, UnitActor *, s32);

#pragma opt_lifetimes off
void UnitActor_RunTintedAnimationSwitchTask(TaskYieldAccess *self)
{
    AnimationSwitchContext *context;
    s32 hasFadeCompanion;
    s32 i;
    u8 facing;
    context = self->context;
    hasFadeCompanion = 0;
    if (context->actor->flags & 4) {
        UnitActor_SetPivot(context->actor, 0, -16);
        hasFadeCompanion = 1;
        context->actor->unk_f4 |= 0x20;
    }
    if (hasFadeCompanion != 0) {
        TaskDataAccess *fadeTask = Task_Create(5, UnitActor_RunAnimationSwitchFadeTask, 0x1000, 0xa9);
        fadeTask->context = self->context;
    }
    i = 0;
    do {
        UnitActor_ApplyPaletteWhiteTint(context->actor, i);
        self->yield(1);
        i++;
    } while (i <= 0x1f);
    if (hasFadeCompanion != 0) {
        goto c1;
    b1:
        self->yield(1);
    c1:
        if (context->fadeOutReady == 0) goto b1;
    }
    context->actor->unk_f4 &= ~0x40;
    context->actor->flags &= ~0x100;
    if (context->shrinking != 0) {
        context->actor->flags |= 0x100;
    }
    facing = UnitActor_GetDirection(context->actor);
    UnitActor_SetTextureUploadOnReuseSuppressed(context->actor, 0);
    context->actor->flags &= ~0x400;
w1:
    if (UnitActor_SwitchAnimation(context->manager, context->actor, 1, facing, 0, 1, 0) == 0) {
        self->yield(1);
        goto w1;
    }
    UnitActor_ApplyAnimationControlFlags(context->manager, context->actor, 2);
w2:
    UnitActor_PreparePaletteBuffer(context->manager, context->actor);
    if ((context->actor->unk_f4 & 0x40) == 0) {
        self->yield(1);
        goto w2;
    }
    goto c3;
b3:
    self->yield(1);
c3:
    if (UnitActor_PreparePaletteSource(context->manager, context->actor, 1) == 0) goto b3;
    context->fadeOutReady = 0;
    context->scaleRestoreReady = 1;
    i = 0x1f;
    do {
        UnitActor_ApplyPaletteWhiteTint(context->actor, i);
        self->yield(1);
    } while (--i >= 0);
    if (hasFadeCompanion != 0) {
        goto c4;
    b4:
        self->yield(1);
    c4:
        if (context->fadeInComplete == 0) goto b4;
    }
    context->actor->unk_f4 &= ~0x40;
    context->actor->unk_f4 &= ~0x20;
    context->actor->unk_f4 &= ~8;
    UnitActor_SetPivot(context->actor, 0, 0);
    context->switchTaskComplete = 1;
}
