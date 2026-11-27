#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinBuildScoredAiTargetTileListArgumentFormat[];
extern S *data_02131168;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_BuildScoredAiTargetTileList(void *, s32, s32, s32);
s32 ScriptBuiltin_BuildScoredAiTargetTileList(S *s)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(s, gScriptBuiltinBuildScoredAiTargetTileListArgumentFormat, &a, &b, &c);
    s->f208 = Battle_BuildScoredAiTargetTileList(data_02131168, a, (u16)b, c);
    return 2;
}
