#include "script_vm.h"
extern u8 gScriptBuiltinBuildFilteredAiAbilityListArgumentFormat[];
#include "battle_action.h"
extern u32 Battle_BuildFilteredAiAbilityList(UnitAiRuntime *aiContext, u32 filterOptions);
s32 ScriptBuiltin_BuildFilteredAiAbilityList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildFilteredAiAbilityListArgumentFormat, &x);
    vmView->intResult = Battle_BuildFilteredAiAbilityList(gBattleCurrentUnitAiRuntime[0], x);
    return 2;
}
