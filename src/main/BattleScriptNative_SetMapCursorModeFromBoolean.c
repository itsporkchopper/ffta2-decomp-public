#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetMapCursorModeFromBooleanArgumentFormat[];
extern void func_020a0798(u32);
extern void Map_SetCursorTileDrawEnabled(s32);
s32 BattleScriptNative_SetMapCursorModeFromBoolean(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gBattleScriptNativeSetMapCursorModeFromBooleanArgumentFormat, &a);
    func_020a0798((a != 0 ? 4 : 0) & 0xff);
    Map_SetCursorTileDrawEnabled(0);
    return 2;
}
