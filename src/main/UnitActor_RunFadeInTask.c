#include "types.h"

typedef struct Q {
    u8 pad[0x12];
    u16 flags;
} Q;

typedef struct O {
    u8 pad[0x5a];
    u8 alpha;
    u8 pad2[0xc4 - 0x5b];
    Q *commandHead;
} O;

typedef struct X {
    O *actor;
    u32 stepCount;
} X;

typedef struct S {
    u8 pad[8];
    X *context;
    void (*yield)(s32);
} S;

extern void UnitActor_SetVisible(O *, s32);
extern void UnitActor_SetAnimationPaused(O *, s32);
extern void UnitActor_SetAlpha(O *, u8);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);

void UnitActor_RunFadeInTask(S *task)
{
    X *fadeContext = task->context;
    s32 alphaFx12 = fadeContext->actor->alpha << 12;
    s32 alphaStepFx12;
    u32 i;
    UnitActor_SetVisible(fadeContext->actor, 1);
    if (fadeContext->stepCount != 0 && alphaFx12 < 0x1f) {
        alphaStepFx12 = (0x1f000 - alphaFx12) / fadeContext->stepCount;
        if (alphaStepFx12 <= 0) alphaStepFx12 = 1;
        i = 0;
        goto lc;
    lb:
        {
            alphaFx12 += alphaStepFx12;
            if (alphaFx12 > 0x1f000) alphaFx12 = 0x1f000;
            UnitActor_SetAlpha(fadeContext->actor, alphaFx12 >> 12);
            task->yield(1);
            i++;
        }
    lc:
        if (i < fadeContext->stepCount) goto lb;
    }
    UnitActor_SetAlpha(fadeContext->actor, 0x1f);
    UnitActor_SetVisible(fadeContext->actor, 1);
    UnitActor_SetAnimationPaused(fadeContext->actor, 0);
    fadeContext->actor->commandHead->flags = 0;
    fadeContext->actor->commandHead = List_Remove(fadeContext->actor->commandHead, fadeContext->actor->commandHead);
    Mem_Free(fadeContext);
}
