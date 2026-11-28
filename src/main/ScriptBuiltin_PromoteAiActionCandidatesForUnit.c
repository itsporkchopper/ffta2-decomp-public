#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinPromoteAiActionCandidatesForUnitArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern s32 Battle_PromoteAiActionCandidatesForUnit(void *, s32, s32);
s32 ScriptBuiltin_PromoteAiActionCandidatesForUnit(void *vmContext, u32 functionId)
{
    S *s = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(s, gScriptBuiltinPromoteAiActionCandidatesForUnitArgumentFormat, &a, &b);
    s->f208 = Battle_PromoteAiActionCandidatesForUnit(gBattleCurrentUnitAiRuntime, a, b);
    return 2;
}
