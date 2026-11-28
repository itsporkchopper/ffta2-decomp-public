#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorAnimationLoopingArgumentFormat[];
extern void UnitActorManager_SetAnimationLooping(void *, void *, s32);
s32 BattleScriptNative_SetUnitActorAnimationLooping(void *vm, u32 functionId)
{
    s32 unitKey, loopingArgument;
    void *actor;
    ScriptVm_ReadArguments(vm, gBattleScriptSetUnitActorAnimationLoopingArgumentFormat, &unitKey, &loopingArgument);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey);
    UnitActorManager_SetAnimationLooping(Battle_GetContext() + 0x1b8 + 0x9c00, actor, loopingArgument);
    return 2;
}
