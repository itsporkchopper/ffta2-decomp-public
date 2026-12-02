#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeSetUnitActorVisibleArgumentFormat[];
extern void UnitActor_SetVisible(void *, s32);
s32 BattleScriptNative_SetUnitActorVisible(void *vmContext, u32 functionId)
{
    s32 unitKey, visible;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorVisibleArgumentFormat, &unitKey, &visible);
    UnitActor_SetVisible(UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey), visible);
    return 2;
}
