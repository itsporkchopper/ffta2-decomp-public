#include "types.h"
#include "script_vm.h"
extern u8 gScriptBuiltinSortAiAbilityListArgumentFormat[];
#include "battle_action.h"
extern void Battle_SortAiAbilityListByMode(UnitAiRuntime *aiContext, u32 k);
s32 ScriptBuiltin_SortAiAbilityList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSortAiAbilityListArgumentFormat, &x);
    Battle_SortAiAbilityListByMode(gBattleCurrentUnitAiRuntime[0], x);
    return 2;
}
