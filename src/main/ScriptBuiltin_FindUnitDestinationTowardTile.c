#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinFindUnitDestinationTowardTileArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_FindUnitReachableDestinationTowardTile(UnitAiRuntime *, s32, s32, u8 *, u8 *);
s32 ScriptBuiltin_FindUnitDestinationTowardTile(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    s32 *c, *d;
    u8 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindUnitDestinationTowardTileArgumentFormat, &a, &b, &c, &d);
    vmView->intResult = Battle_FindUnitReachableDestinationTowardTile(gBattleCurrentUnitAiRuntime[0], (u8)a, (u8)b, &x, &y);
    *c = x;
    *d = y;
    return 2;
}
