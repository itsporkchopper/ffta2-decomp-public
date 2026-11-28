#include "types.h"
extern const char gScriptBuiltinScoreAndSortAiActionCandidatesArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_ScoreAndSortAiActionCandidates(void *, s32);
s32 ScriptBuiltin_ScoreAndSortAiActionCandidates(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinScoreAndSortAiActionCandidatesArgumentFormat, &a);
    Battle_ScoreAndSortAiActionCandidates(gBattleCurrentUnitAiRuntime, a);
    return 2;
}
