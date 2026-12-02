#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeGetUnitActorAlphaArgumentFormat[];
s32 BattleScriptNative_GetUnitActorAlpha(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetUnitActorAlphaArgumentFormat, &unit);
    vmView->intResult = ((UnitActor *)UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit))->alpha;
    return 2;
}
