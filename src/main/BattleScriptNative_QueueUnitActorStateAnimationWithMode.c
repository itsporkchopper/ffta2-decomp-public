#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptQueueUnitActorStateAnimationWithModeArgumentFormat[];
extern void UnitActor_QueueStateAnimationByUnit(void *, s32, s32);
s32 BattleScriptNative_QueueUnitActorStateAnimationWithMode(void *vmContext, u32 functionId)
{
    s32 unitKey, mode;
    ScriptVm_ReadArguments(vmContext, gBattleScriptQueueUnitActorStateAnimationWithModeArgumentFormat, &unitKey, &mode);
    UnitActor_QueueStateAnimationByUnit(&Battle_GetContext()->actorManager, unitKey, mode);
    return 2;
}
