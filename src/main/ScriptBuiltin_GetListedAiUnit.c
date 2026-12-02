#include "script_vm.h"
#include "battle_action.h"
extern u8 gScriptBuiltinGetListedAiUnitArgumentFormat[];
extern u32 UnitList_GetFilteredBattleUnitAtIndex(UnitAiRuntime *listContext, u32 i);
s32 ScriptBuiltin_GetListedAiUnit(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetListedAiUnitArgumentFormat, &x);
    vmView->intResult = UnitList_GetFilteredBattleUnitAtIndex(gBattleCurrentUnitAiRuntime[0], x);
    return 2;
}
