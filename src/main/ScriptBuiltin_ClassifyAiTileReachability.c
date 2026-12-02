#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinClassifyAiTileReachabilityArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_ClassifyUnitAiTileReachability(UnitAiRuntime *, s32, s32);
s32 ScriptBuiltin_ClassifyAiTileReachability(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinClassifyAiTileReachabilityArgumentFormat, &a, &b);
    vmView->intResult = Battle_ClassifyUnitAiTileReachability(gBattleCurrentUnitAiRuntime[0], (u8)a, (u8)b);
    return 2;
}
