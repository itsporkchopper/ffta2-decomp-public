#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorAnimationPausedArgumentFormat[];
extern void UnitActorManager_SetAnimationPaused(void *, void *, s32);
s32 BattleScriptNative_SetUnitActorAnimationPaused(void *vmContext, u32 functionId)
{
    s32 unitKey, pausedArgument;
    void *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptSetUnitActorAnimationPausedArgumentFormat, &unitKey, &pausedArgument);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    UnitActorManager_SetAnimationPaused(&Battle_GetContext()->actorManager, actor, pausedArgument);
    return 2;
}
