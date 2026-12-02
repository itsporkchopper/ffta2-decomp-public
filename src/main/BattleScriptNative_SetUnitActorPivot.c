#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorPivotArgumentFormat[];
extern void UnitActor_SetPivot(void *, s16, s16);
s32 BattleScriptNative_SetUnitActorPivot(void *vmContext, u32 functionId)
{
    s32 unitKey, firstPivotCoordinate, secondPivotCoordinate;
    ScriptVm_ReadArguments(vmContext, gBattleScriptSetUnitActorPivotArgumentFormat, &unitKey, &firstPivotCoordinate, &secondPivotCoordinate);
    UnitActor_SetPivot(UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey), firstPivotCoordinate, secondPivotCoordinate);
    return 2;
}
