#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dde4[];
extern void Unit_ApplyMappedTypeFromSource(s32, s32);
extern void Unit_ResetTypeAndBaseProperties(s32, s32);
s32 BattleScriptNative_SetOrResetUnitTypeFromSource(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211dde4, &a, &b);
    if (b != 0) Unit_ApplyMappedTypeFromSource(a, b); else Unit_ResetTypeAndBaseProperties(a, b);
    return 2;
}
