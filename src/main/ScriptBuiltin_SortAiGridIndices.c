#include "script_vm.h"
#include "battle_action.h"
extern u8 gScriptBuiltinSortAiGridIndicesArgumentFormat[];
extern u32 Array_SortGridIndicesByMode(UnitAiRuntime *aiContext, u32 k, u32 rebuildList);
s32 ScriptBuiltin_SortAiGridIndices(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSortAiGridIndicesArgumentFormat, &x, &y);
    vmView->intResult = Array_SortGridIndicesByMode(gBattleCurrentUnitAiRuntime[0], x, y);
    return 2;
}
