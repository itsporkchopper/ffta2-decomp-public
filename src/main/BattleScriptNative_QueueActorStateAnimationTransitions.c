#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptNativeQueueActorStateAnimationTransitionsArgumentFormat[];
extern void UnitActorManager_QueueStateAnimationTransitions(void *, s32, s32);
s32 BattleScriptNative_QueueActorStateAnimationTransitions(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeQueueActorStateAnimationTransitionsArgumentFormat, &a);
    UnitActorManager_QueueStateAnimationTransitions(&Battle_GetContext()->actorManager, a, 0);
    return 2;
}
