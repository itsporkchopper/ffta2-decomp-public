#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeSetUnitActorColorArgumentFormat[];
extern void UnitActor_SetColor(void *, u16);
s32 BattleScriptNative_SetUnitActorColor(void *vm, u32 functionId)
{
    s32 unit, color;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorColorArgumentFormat, &unit, &color);
    UnitActor_SetColor(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit), color);
    return 2;
}
