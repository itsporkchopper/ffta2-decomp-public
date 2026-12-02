#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptGetUnitActorDirectionArgumentFormat[];
extern u32 UnitActor_GetDirection(void *);
s32 BattleScriptNative_GetUnitActorDirection(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unitKey;
    ScriptVm_ReadArguments(vmView, gBattleScriptGetUnitActorDirectionArgumentFormat, &unitKey);
    vmView->intResult = UnitActor_GetDirection(UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey));
    return 2;
}
