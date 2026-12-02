#include "battle_context.h"
#include "script_vm.h"
extern const char gBattleScriptNativeSetUnitActorWorldPositionArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetWorldPosition(void *, s16, s16, s16);
s32 BattleScriptNative_SetUnitActorWorldPosition(void *vmContext, u32 functionId)
{
    s32 unit, worldX, worldHeight, worldZ;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorWorldPositionArgumentFormat, &unit, &worldX, &worldHeight, &worldZ);
    UnitActor_SetWorldPosition(UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit), worldX, worldHeight, worldZ);
    return 2;
}
