#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSetAiCandidateFootprintRejectionArgumentFormat[];
#include "battle_action.h"
extern void Battle_SetFilteredAiCandidateFootprintRejection(UnitAiRuntime *, s32, s32);
s32 ScriptBuiltin_SetAiCandidateFootprintRejection(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetAiCandidateFootprintRejectionArgumentFormat, &a, &b);
    Battle_SetFilteredAiCandidateFootprintRejection(gBattleCurrentUnitAiRuntime[0], a, b);
    return 2;
}
