#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinFindDestinationNearTileArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_FindReachableDestinationNearTile(UnitAiRuntime *, s32, s32, s32, s32);
s32 ScriptBuiltin_FindDestinationNearTile(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b, c, d;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindDestinationNearTileArgumentFormat, &a, &b, &c, &d);
    vmView->intResult = Battle_FindReachableDestinationNearTile(gBattleCurrentUnitAiRuntime[0], a, b, c, d);
    return 2;
}
