#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetMapCursorModeFromBooleanArgumentFormat[];
extern void MapCursor_SetMode(u32);
extern void Map_SetCursorTileDrawEnabled(s32);
s32 BattleScriptNative_SetMapCursorModeFromBoolean(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetMapCursorModeFromBooleanArgumentFormat, &a);
    MapCursor_SetMode((a != 0 ? 4 : 0) & 0xff);
    Map_SetCursorTileDrawEnabled(0);
    return 2;
}
