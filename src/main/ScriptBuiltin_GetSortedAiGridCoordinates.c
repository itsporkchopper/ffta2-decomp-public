#include "script_vm.h"
extern u8 gScriptBuiltinGetSortedAiGridCoordinatesArgumentFormat[];
#include "battle_action.h"
extern u32 Array_GetSortedGridCoordinates(UnitAiRuntime *aiContext, u32 i, u8 *tileXOut, u8 *tileYOut);
s32 ScriptBuiltin_GetSortedAiGridCoordinates(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 *p, *q;
    u32 v;
    u8 b5, b4;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetSortedAiGridCoordinatesArgumentFormat, &v, (u32 *)&p, &q);
    vmView->intResult = Array_GetSortedGridCoordinates(gBattleCurrentUnitAiRuntime[0], v, &b5, &b4);
    *p = b5;
    *q = b4;
    return 2;
}
