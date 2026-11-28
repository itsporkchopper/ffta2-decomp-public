#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinBuildAiActionCandidatesForUnitsArgumentFormat[];
extern void **gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Unit_TestFlag(void *, s32);
extern s32 Battle_BuildAiActionCandidatesForUnits(void *, s32, s32, s32, void *);
s32 ScriptBuiltin_BuildAiActionCandidatesForUnits(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    void *p;
    s32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildAiActionCandidatesForUnitsArgumentFormat, &a);
    p = *gBattleCurrentUnitAiRuntime;
    x = Unit_TestFlag(p, 0x1e);
    y = Unit_TestFlag(p, 0x1d);
    vmView->f208 = Battle_BuildAiActionCandidatesForUnits(gBattleCurrentUnitAiRuntime, a, x, y, p);
    return 2;
}
