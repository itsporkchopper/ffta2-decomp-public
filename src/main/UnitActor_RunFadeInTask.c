#include "types.h"
#include "unit_actor.h"

typedef struct FadeContext {
    UnitActor *actor;
    u32 stepCount;
} FadeContext;

typedef struct TaskYieldAccess {
    u8 pad[8];
    FadeContext *context;
    void (*yield)(s32);
} TaskYieldAccess;

extern void UnitActor_SetVisible(UnitActor *, s32);
extern void UnitActor_SetAnimationPaused(UnitActor *, s32);
extern void UnitActor_SetAlpha(UnitActor *, u8);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);

void UnitActor_RunFadeInTask(TaskYieldAccess *task)
{
    FadeContext *fadeContext = task->context;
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
