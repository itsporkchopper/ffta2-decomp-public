#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeGetUnitActorColorArgumentFormat[];
extern u32 UnitActor_GetColor(void *);
s32 BattleScriptNative_GetUnitActorColor(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetUnitActorColorArgumentFormat, &unit);
    vmView->intResult = UnitActor_GetColor(UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit));
    return 2;
}
