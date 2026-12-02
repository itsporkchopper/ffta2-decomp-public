#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinFindReachableAiGridDestinationArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_FindReachableSortedGridDestination(UnitAiRuntime *, s32, s32, u8 *);
s32 ScriptBuiltin_FindReachableAiGridDestination(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    s32 *c;
    s32 *d;
    s32 b;
    u8 x[2];
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindReachableAiGridDestinationArgumentFormat, &a, &b, &c, &d);
    vmView->intResult = Battle_FindReachableSortedGridDestination(gBattleCurrentUnitAiRuntime[0], a, b, x);
    *c = x[0];
    *d = x[1];
    return 2;
}
