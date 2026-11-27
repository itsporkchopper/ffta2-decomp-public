#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinBuildAiActionCandidatesForUnitsArgumentFormat[];
extern void **data_02131168;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Unit_TestFlag(void *, s32);
extern s32 Battle_BuildAiActionCandidatesForUnits(void *, s32, s32, s32, void *);
s32 ScriptBuiltin_BuildAiActionCandidatesForUnits(S *s)
{
    s32 a;
    void *p;
    s32 x, y;
    ScriptVm_ReadArguments(s, gScriptBuiltinBuildAiActionCandidatesForUnitsArgumentFormat, &a);
    p = *data_02131168;
    x = Unit_TestFlag(p, 0x1e);
    y = Unit_TestFlag(p, 0x1d);
    s->f208 = Battle_BuildAiActionCandidatesForUnits(data_02131168, a, x, y, p);
    return 2;
}
