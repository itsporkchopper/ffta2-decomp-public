#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinQueryAiGridCellArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_QueryAiGridCell(UnitAiRuntime *, s32, s32, s32);
s32 ScriptBuiltin_QueryAiGridCell(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 queryKind, gridTileX, gridTileY;
    s32 d;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueryAiGridCellArgumentFormat, &queryKind, &gridTileX, &gridTileY);
    vmView->intResult = Battle_QueryAiGridCell(gBattleCurrentUnitAiRuntime[0], queryKind, (u8)gridTileX, (u8)gridTileY);
    return 2;
}
