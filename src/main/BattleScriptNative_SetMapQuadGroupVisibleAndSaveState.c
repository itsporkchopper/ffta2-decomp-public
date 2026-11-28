#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetMapQuadGroupVisibleAndSaveStateArgumentFormat[];
extern void Map_SetQuadGroupVisibleAndSaveState(u32, s32);
s32 BattleScriptNative_SetMapQuadGroupVisibleAndSaveState(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetMapQuadGroupVisibleAndSaveStateArgumentFormat, &a, &b);
    Map_SetQuadGroupVisibleAndSaveState(a & 0xff, b);
    return 2;
}
