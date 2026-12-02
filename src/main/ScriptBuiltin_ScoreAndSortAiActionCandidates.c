#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinScoreAndSortAiActionCandidatesArgumentFormat[];
#include "battle_action.h"
extern void Battle_ScoreAndSortAiActionCandidates(UnitAiRuntime *, s32);
s32 ScriptBuiltin_ScoreAndSortAiActionCandidates(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinScoreAndSortAiActionCandidatesArgumentFormat, &a);
    Battle_ScoreAndSortAiActionCandidates(gBattleCurrentUnitAiRuntime[0], a);
    return 2;
}
