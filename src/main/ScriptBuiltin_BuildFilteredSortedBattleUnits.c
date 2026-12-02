#include "script_vm.h"
#include "battle_action.h"
extern u8 gScriptBuiltinBuildFilteredSortedBattleUnitsArgumentFormat[];
extern u32 UnitList_BuildFilteredSortedBattleUnits(UnitAiRuntime *listContext, u32 filterFlags, u32 sortMode);
s32 ScriptBuiltin_BuildFilteredSortedBattleUnits(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildFilteredSortedBattleUnitsArgumentFormat, &x, &y);
    vmView->intResult = UnitList_BuildFilteredSortedBattleUnits(gBattleCurrentUnitAiRuntime[0], x, y);
    return 2;
}
