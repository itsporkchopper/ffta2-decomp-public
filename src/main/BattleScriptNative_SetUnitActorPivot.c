#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorPivotArgumentFormat[];
extern void UnitActor_SetPivot(void *, s16, s16);
s32 BattleScriptNative_SetUnitActorPivot(void *vm, u32 functionId)
{
    s32 unitKey, firstPivotCoordinate, secondPivotCoordinate;
    ScriptVm_ReadArguments(vm, gBattleScriptSetUnitActorPivotArgumentFormat, &unitKey, &firstPivotCoordinate, &secondPivotCoordinate);
    UnitActor_SetPivot(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey), firstPivotCoordinate, secondPivotCoordinate);
    return 2;
}
