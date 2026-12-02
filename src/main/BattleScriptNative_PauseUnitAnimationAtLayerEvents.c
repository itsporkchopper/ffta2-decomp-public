#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptNativePauseUnitAnimationAtLayerEventsArgumentFormat[];
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_QueueAnimationByUnit(s32, u32, u32, u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
extern u32 UnitActor_CollectAnimationLayerEvents(s16 *eventValuesOut, UnitActor *actor, s32 layerIndex);
extern void UnitActor_SetAnimationLayerPaused(UnitActor *actor, s32 layerIndex, s32 paused);
extern s32 UnitActor_IsAnimationFinished(void *);
extern void UnitActorManager_SetAnimationPaused(void *, void *, s32);
typedef struct { struct { u8 pad[0xc]; void (*yield)(s32); } *task; } BattleScriptContextAccess;
s32 BattleScriptNative_PauseUnitAnimationAtLayerEvents(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s16 layerEvents[8];
    s32 unitKey, animationId, directionCode, layerEventId, pendingLayerMask;
    BattleScriptContextAccess *context;
    void *actor;
    s32 i;
    s32 j;
    s32 eventCount;
    context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativePauseUnitAnimationAtLayerEventsArgumentFormat, &unitKey, &animationId, &directionCode, &layerEventId, &pendingLayerMask);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    if (animationId != 0xff) UnitActor_QueueAnimationByUnit(unitKey, (u16)animationId, directionCode & 0xff, 0, 0);
w0:
    context->task->yield(1);
    if (UnitActor_IsQueueEmptyByUnit(&Battle_GetContext()->actorManager, unitKey) == 0) goto w0;
    goto test;
top:
    i = 0;
    goto icond;
ibody:
    if (pendingLayerMask & (1 << i)) {
        eventCount = UnitActor_CollectAnimationLayerEvents(layerEvents, actor, i);
        if (eventCount != 0) {
            j = 0;
            goto jcond;
jbody:
            if ((s16)layerEventId == layerEvents[j]) {
                pendingLayerMask = pendingLayerMask & ~(1 << i);
                UnitActor_SetAnimationLayerPaused(actor, i, 1);
                goto inext;
            }
            j++;
jcond:
            if (j < eventCount) goto jbody;
        }
    }
inext:
    i++;
icond:
    if (i < 4) goto ibody;
    if (pendingLayerMask == 0) goto end;
    if (UnitActor_IsAnimationFinished(actor) != 0) goto end;
    context->task->yield(1);
test:
    if (pendingLayerMask != 0) goto top;
end:
    i = 0;
    j = 0;
    goto fcond;
fbody:
    UnitActor_SetAnimationLayerPaused(actor, i, j);
    i++;
fcond:
    if (i < 4) goto fbody;
    UnitActorManager_SetAnimationPaused(&Battle_GetContext()->actorManager, actor, 1);
    return 2;
}
