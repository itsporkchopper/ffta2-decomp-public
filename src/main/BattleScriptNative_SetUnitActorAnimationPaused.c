#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorAnimationPausedArgumentFormat[];
extern void UnitActorManager_SetAnimationPaused(void *, void *, s32);
s32 BattleScriptNative_SetUnitActorAnimationPaused(void *vm, u32 functionId)
{
    s32 unitKey, pausedArgument;
    void *actor;
    ScriptVm_ReadArguments(vm, gBattleScriptSetUnitActorAnimationPausedArgumentFormat, &unitKey, &pausedArgument);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey);
    UnitActorManager_SetAnimationPaused(Battle_GetContext() + 0x1b8 + 0x9c00, actor, pausedArgument);
    return 2;
}
