#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinInvalidateAiActionCandidatesByFlagsArgumentFormat[];
extern void *data_02131168;
extern void Battle_InvalidateAiActionCandidatesByFlags(void *, s32);
s32 ScriptBuiltin_InvalidateAiActionCandidatesByFlags(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinInvalidateAiActionCandidatesByFlagsArgumentFormat, &a);
    Battle_InvalidateAiActionCandidatesByFlags(data_02131168, a);
    return 2;
}
