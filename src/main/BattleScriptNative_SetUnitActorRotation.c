#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorRotationArgumentFormat[];
extern void UnitActor_SetRotation(void *, u16);
s32 BattleScriptNative_SetUnitActorRotation(void *vmContext, u32 functionId)
{
    s32 unitKey, rotationValue;
    ScriptVm_ReadArguments(vmContext, gBattleScriptSetUnitActorRotationArgumentFormat, &unitKey, &rotationValue);
    UnitActor_SetRotation(UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey), rotationValue);
    return 2;
}
