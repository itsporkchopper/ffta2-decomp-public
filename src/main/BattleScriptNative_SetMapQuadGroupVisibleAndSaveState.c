#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dea4[];
extern void Map_SetQuadGroupVisibleAndSaveState(u32, s32);
s32 BattleScriptNative_SetMapQuadGroupVisibleAndSaveState(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211dea4, &a, &b);
    Map_SetQuadGroupVisibleAndSaveState(a & 0xff, b);
    return 2;
}
