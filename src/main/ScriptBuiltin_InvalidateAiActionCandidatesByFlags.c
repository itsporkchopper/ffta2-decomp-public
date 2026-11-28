#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinInvalidateAiActionCandidatesByFlagsArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern void Battle_InvalidateAiActionCandidatesByFlags(void *, s32);
s32 ScriptBuiltin_InvalidateAiActionCandidatesByFlags(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinInvalidateAiActionCandidatesByFlagsArgumentFormat, &a);
    Battle_InvalidateAiActionCandidatesByFlags(gBattleCurrentUnitAiRuntime, a);
    return 2;
}
