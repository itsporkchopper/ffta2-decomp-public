#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinReadAiActionCandidateArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_ReadAiActionCandidate(UnitAiRuntime *, s32, s32, u16 *);
s32 ScriptBuiltin_ReadAiActionCandidate(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    s32 *c;
    u16 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinReadAiActionCandidateArgumentFormat, &a, &b, &c);
    vmView->intResult = Battle_ReadAiActionCandidate(gBattleCurrentUnitAiRuntime[0], a, b, &x);
    *c = x;
    return 2;
}
