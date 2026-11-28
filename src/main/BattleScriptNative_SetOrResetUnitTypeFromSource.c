#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetOrResetUnitTypeFromSourceArgumentFormat[];
extern void Unit_ApplyMappedTypeFromSource(s32, s32);
extern void Unit_ResetTypeAndBaseProperties(s32, s32);
s32 BattleScriptNative_SetOrResetUnitTypeFromSource(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetOrResetUnitTypeFromSourceArgumentFormat, &a, &b);
    if (b != 0) Unit_ApplyMappedTypeFromSource(a, b); else Unit_ResetTypeAndBaseProperties(a, b);
    return 2;
}
