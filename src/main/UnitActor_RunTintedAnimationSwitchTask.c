#include "types.h"

typedef struct ActorAnimationSwitchAccess {
    u8 pad[0xda];
    u16 actorFlags;
    u8 pad3[0xf4 - 0xdc];
    u8 ff4;
} ActorAnimationSwitchAccess;

typedef struct AnimationSwitchContext {
    void *manager;
    ActorAnimationSwitchAccess *actor;
    u8 pad[4];
    s32 scaleRestoreReady;
    s32 switchTaskComplete;
    s32 f14;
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

extern void UnitActor_SetPivot(ActorAnimationSwitchAccess *, s32, s32);
extern TaskDataAccess *Task_Create(s32, void *, s32, s32);
extern void UnitActor_RunAnimationSwitchFadeTask(void);
extern void UnitActor_ApplyPaletteWhiteTint(ActorAnimationSwitchAccess *, s32);
extern u8 UnitActor_GetDirection(ActorAnimationSwitchAccess *);
extern void UnitActor_SetTextureUploadOnReuseSuppressed(ActorAnimationSwitchAccess *, s32);
extern s32 UnitActor_SwitchAnimation(void *, ActorAnimationSwitchAccess *, s32, u8, s32, s32, s32);
extern void UnitActor_ApplyAnimationControlFlags(void *, ActorAnimationSwitchAccess *, s32);
extern void UnitActor_PreparePaletteBuffer(void *, ActorAnimationSwitchAccess *);
extern s32 UnitActor_PreparePaletteSource(void *, ActorAnimationSwitchAccess *, s32);

#pragma opt_lifetimes off
void UnitActor_RunTintedAnimationSwitchTask(TaskYieldAccess *self)
{
    AnimationSwitchContext *context;
    s32 hasFadeCompanion;
    s32 i;
    u8 facing;
    context = self->context;
    hasFadeCompanion = 0;
    if (context->actor->actorFlags & 4) {
        UnitActor_SetPivot(context->actor, 0, -16);
        hasFadeCompanion = 1;
        context->actor->ff4 |= 0x20;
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
    context->actor->ff4 &= ~0x40;
    context->actor->actorFlags &= ~0x100;
    if (context->f14 != 0) {
        context->actor->actorFlags |= 0x100;
    }
    facing = UnitActor_GetDirection(context->actor);
    UnitActor_SetTextureUploadOnReuseSuppressed(context->actor, 0);
    context->actor->actorFlags &= ~0x400;
w1:
    if (UnitActor_SwitchAnimation(context->manager, context->actor, 1, facing, 0, 1, 0) == 0) {
        self->yield(1);
        goto w1;
    }
    UnitActor_ApplyAnimationControlFlags(context->manager, context->actor, 2);
w2:
    UnitActor_PreparePaletteBuffer(context->manager, context->actor);
    if ((context->actor->ff4 & 0x40) == 0) {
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
    context->actor->ff4 &= ~0x40;
    context->actor->ff4 &= ~0x20;
    context->actor->ff4 &= ~8;
    UnitActor_SetPivot(context->actor, 0, 0);
    context->switchTaskComplete = 1;
}
