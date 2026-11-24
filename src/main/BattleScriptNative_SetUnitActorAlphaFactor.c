#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de6c[];
extern void UnitActor_SetAlphaFactorByUnit(s32, s32);
s32 BattleScriptNative_SetUnitActorAlphaFactor(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211de6c, &a, &b);
    UnitActor_SetAlphaFactorByUnit(a, b);
    return 2;
}
