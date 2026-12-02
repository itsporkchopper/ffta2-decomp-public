#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptNativeWaitUnitActorAnimationArgumentFormat[];
extern void UnitActor_QueueAnimationWaitByUnit(s32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
typedef struct { struct { u8 pad[0xc]; void (*yield)(s32); } *task; } BattleScriptContextAccess;
s32 BattleScriptNative_WaitUnitActorAnimation(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unitKey;
    BattleScriptContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeWaitUnitActorAnimationArgumentFormat, &unitKey);
    UnitActor_QueueAnimationWaitByUnit(unitKey);
    goto cond;
body:
    context->task->yield(1);
cond:
    if (UnitActor_IsQueueEmptyByUnit(&Battle_GetContext()->actorManager, unitKey) == 0) goto body;
    return 2;
}
