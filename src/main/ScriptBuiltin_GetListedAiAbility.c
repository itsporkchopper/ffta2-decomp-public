#include "script_vm.h"
extern u8 gScriptBuiltinGetListedAiAbilityArgumentFormat[];
#include "battle_action.h"
extern u32 Battle_GetListedAiAbility(UnitAiRuntime *aiContext, u32 idx);
s32 ScriptBuiltin_GetListedAiAbility(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetListedAiAbilityArgumentFormat, &x);
    vmView->intResult = Battle_GetListedAiAbility(gBattleCurrentUnitAiRuntime[0], x);
    return 2;
}
