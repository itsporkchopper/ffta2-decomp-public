#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinBuildScoredAiTargetTileListArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_BuildScoredAiTargetTileList(UnitAiRuntime *, s32, s32, s32);
s32 ScriptBuiltin_BuildScoredAiTargetTileList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b, c;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildScoredAiTargetTileListArgumentFormat, &a, &b, &c);
    vmView->intResult = Battle_BuildScoredAiTargetTileList(gBattleCurrentUnitAiRuntime[0], a, (u16)b, c);
    return 2;
}
