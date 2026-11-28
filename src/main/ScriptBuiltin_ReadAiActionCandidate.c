#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinReadAiActionCandidateArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_ReadAiActionCandidate(void *, s32, s32, u16 *);
s32 ScriptBuiltin_ReadAiActionCandidate(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    s32 *c;
    u16 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinReadAiActionCandidateArgumentFormat, &a, &b, &c);
    vmView->f208 = Battle_ReadAiActionCandidate(gBattleCurrentUnitAiRuntime, a, b, &x);
    *c = x;
    return 2;
}
