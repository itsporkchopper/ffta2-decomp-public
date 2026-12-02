#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinBuildAiActionCandidatesForUnitsArgumentFormat[];
#include "battle_action.h"
extern s32 Unit_TestFlag(u32, s32);
extern s32 Battle_BuildAiActionCandidatesForUnits(UnitAiRuntime *, s32, s32, s32, u32);
s32 ScriptBuiltin_BuildAiActionCandidatesForUnits(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    u32 p;
    s32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildAiActionCandidatesForUnitsArgumentFormat, &a);
    p = gBattleCurrentUnitAiRuntime[0]->actingUnit;
    x = Unit_TestFlag(p, 0x1e);
    y = Unit_TestFlag(p, 0x1d);
    vmView->intResult = Battle_BuildAiActionCandidatesForUnits(gBattleCurrentUnitAiRuntime[0], a, x, y, p);
    return 2;
}
