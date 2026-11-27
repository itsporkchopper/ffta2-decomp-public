#include "types.h"
extern const char gScriptBuiltinSetAiCandidateFootprintRejectionArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_020c8484(void *, s32, s32);
s32 ScriptBuiltin_SetAiCandidateFootprintRejection(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, gScriptBuiltinSetAiCandidateFootprintRejectionArgumentFormat, &a, &b);
    func_020c8484(gBattleCurrentUnitAiRuntime, a, b);
    return 2;
}
