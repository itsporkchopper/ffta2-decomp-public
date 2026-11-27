#include "types.h"
extern const char gScriptBuiltinScoreAndSortAiActionCandidatesArgumentFormat[];
extern void *data_02131168;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_ScoreAndSortAiActionCandidates(void *, s32);
s32 ScriptBuiltin_ScoreAndSortAiActionCandidates(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinScoreAndSortAiActionCandidatesArgumentFormat, &a);
    Battle_ScoreAndSortAiActionCandidates(data_02131168, a);
    return 2;
}
