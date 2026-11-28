#include "types.h"
extern const char gScriptBuiltinSetAiCandidateFootprintRejectionArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetFilteredAiCandidateFootprintRejection(void *, s32, s32);
s32 ScriptBuiltin_SetAiCandidateFootprintRejection(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetAiCandidateFootprintRejectionArgumentFormat, &a, &b);
    Battle_SetFilteredAiCandidateFootprintRejection(gBattleCurrentUnitAiRuntime, a, b);
    return 2;
}
