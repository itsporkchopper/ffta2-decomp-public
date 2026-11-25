#include "types.h"
#pragma opt_lifetimes off

typedef struct ActorSwitchFadeAccess {
    u8 pad[0x56];
    s8 f56;
    s8 f57;
    u8 pad2[2];
    u8 alpha;
    u8 pad3[0xf4 - 0x5b];
    u8 ff4;
} ActorSwitchFadeAccess;

typedef struct AnimationSwitchContext {
    u8 pad[4];
    ActorSwitchFadeAccess *actor;
    u8 pad2[0xc];
    s32 f14;
    s32 fadeOutReady;
    s32 fadeInComplete;
} AnimationSwitchContext;

typedef struct TaskYieldAccess {
    u8 pad[8];
    AnimationSwitchContext *context;
    void (*yield)(s32);
} TaskYieldAccess;

void UnitActor_RunAnimationSwitchFadeTask(TaskYieldAccess *self)
{
    AnimationSwitchContext *context = self->context;
    s32 i;
    s8 a, b;
    context->actor->ff4 |= 4;
    a = context->actor->f56;
    b = context->actor->f57;
    if (context->f14 == 0) {
        i = 0;
        goto c1;
    b1:
        context->actor->f57 = b - i;
        self->yield(1);
        i++;
    c1:
        if (i < 8) goto b1;
        self->yield(4);
    } else {
        self->yield(0xc);
    }
    i = 0x1f;
    goto c2;
b2:
    context->actor->alpha = i;
    self->yield(1);
    i -= 2;
c2:
    if (i >= 0) goto b2;
    context->actor->alpha = 0;
    context->actor->f56 = a;
    context->actor->f57 = b;
    i = 1;
    context->fadeOutReady = 1;
    goto c3;
b3:
    self->yield(i);
c3:
    if (context->fadeOutReady != 0) goto b3;
    i = 0;
    goto c4;
b4:
    context->actor->alpha = i;
    self->yield(1);
    i += 2;
c4:
    if (i < 0x1f) goto b4;
    context->actor->alpha = 0x1f;
    context->actor->ff4 &= ~4;
    context->fadeInComplete = 1;
}
