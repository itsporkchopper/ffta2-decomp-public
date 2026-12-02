#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorAnimationLoopingArgumentFormat[];
extern void UnitActorManager_SetAnimationLooping(void *, void *, s32);
s32 BattleScriptNative_SetUnitActorAnimationLooping(void *vmContext, u32 functionId)
{
    s32 unitKey, loopingArgument;
    void *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptSetUnitActorAnimationLoopingArgumentFormat, &unitKey, &loopingArgument);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    UnitActorManager_SetAnimationLooping(&Battle_GetContext()->actorManager, actor, loopingArgument);
    return 2;
}
