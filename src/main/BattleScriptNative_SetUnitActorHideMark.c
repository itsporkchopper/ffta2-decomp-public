#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptNativeSetUnitActorHideMarkArgumentFormatStorage[];
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetHideMark(void *, s32);
s32 BattleScriptNative_SetUnitActorHideMark(void *vmContext, u32 functionId)
{
    s32 unitKey, hideMark;
    void *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorHideMarkArgumentFormatStorage, &unitKey, &hideMark);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    if (actor != 0) UnitActor_SetHideMark(actor, hideMark);
    return 2;
}
