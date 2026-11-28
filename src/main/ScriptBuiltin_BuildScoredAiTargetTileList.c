#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinBuildScoredAiTargetTileListArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_BuildScoredAiTargetTileList(void *, s32, s32, s32);
s32 ScriptBuiltin_BuildScoredAiTargetTileList(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildScoredAiTargetTileListArgumentFormat, &a, &b, &c);
    vmView->f208 = Battle_BuildScoredAiTargetTileList(gBattleCurrentUnitAiRuntime, a, (u16)b, c);
    return 2;
}
