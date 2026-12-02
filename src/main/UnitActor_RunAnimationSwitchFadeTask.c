#include "types.h"
#include "unit_actor.h"
#pragma opt_lifetimes off

typedef struct AnimationSwitchContext {
    u8 pad[4];
    UnitActor *actor;
    u8 pad2[0xc];
    s32 shrinking;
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
    s8 savedUnk56, savedUnk57;
    context->actor->unk_f4 |= 4;
    savedUnk56 = context->actor->unk_56;
    savedUnk57 = context->actor->unk_57;
    if (context->shrinking == 0) {
        i = 0;
        goto c1;
    b1:
        context->actor->unk_57 = savedUnk57 - i;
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
    context->actor->unk_56 = savedUnk56;
    context->actor->unk_57 = savedUnk57;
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
    context->actor->unk_f4 &= ~4;
    context->fadeInComplete = 1;
}
