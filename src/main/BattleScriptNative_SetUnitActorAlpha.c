#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeSetUnitActorAlphaArgumentFormat[];
extern void UnitActor_SetAlpha(void *, u32);
s32 BattleScriptNative_SetUnitActorAlpha(void *vm, u32 functionId)
{
    s32 unit, alpha;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorAlphaArgumentFormat, &unit, &alpha);
    UnitActor_SetAlpha(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit), (u8)alpha);
    return 2;
}
