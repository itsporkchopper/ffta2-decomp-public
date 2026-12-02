#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeSetUnitActorColorArgumentFormat[];
extern void UnitActor_SetColor(void *, u16);
s32 BattleScriptNative_SetUnitActorColor(void *vmContext, u32 functionId)
{
    s32 unit, color;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorColorArgumentFormat, &unit, &color);
    UnitActor_SetColor(UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit), color);
    return 2;
}
