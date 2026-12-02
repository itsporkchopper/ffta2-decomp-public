#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinPromoteAiActionCandidatesForUnitArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_PromoteAiActionCandidatesForUnit(UnitAiRuntime *, s32, s32);
s32 ScriptBuiltin_PromoteAiActionCandidatesForUnit(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinPromoteAiActionCandidatesForUnitArgumentFormat, &a, &b);
    vmView->intResult = Battle_PromoteAiActionCandidatesForUnit(gBattleCurrentUnitAiRuntime[0], a, b);
    return 2;
}
