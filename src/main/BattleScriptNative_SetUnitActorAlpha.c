#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeSetUnitActorAlphaArgumentFormat[];
extern void UnitActor_SetAlpha(void *, u32);
s32 BattleScriptNative_SetUnitActorAlpha(void *vmContext, u32 functionId)
{
    s32 unit, alpha;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorAlphaArgumentFormat, &unit, &alpha);
    UnitActor_SetAlpha(UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit), (u8)alpha);
    return 2;
}
