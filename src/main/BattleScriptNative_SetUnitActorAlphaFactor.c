#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetUnitActorAlphaFactorArgumentFormat[];
extern void UnitActor_SetAlphaFactorByUnit(s32, s32);
s32 BattleScriptNative_SetUnitActorAlphaFactor(void *vm, u32 functionId)
{
    s32 unit, alphaFactor;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorAlphaFactorArgumentFormat, &unit, &alphaFactor);
    UnitActor_SetAlphaFactorByUnit(unit, alphaFactor);
    return 2;
}
