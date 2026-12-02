#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinInvalidateAiActionCandidatesByFlagsArgumentFormat[];
#include "battle_action.h"
extern void Battle_InvalidateAiActionCandidatesByFlags(void *, s32);
s32 ScriptBuiltin_InvalidateAiActionCandidatesByFlags(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinInvalidateAiActionCandidatesByFlagsArgumentFormat, &a);
    Battle_InvalidateAiActionCandidatesByFlags(gBattleCurrentUnitAiRuntime[0], a);
    return 2;
}
