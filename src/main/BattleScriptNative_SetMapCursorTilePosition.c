#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetMapCursorTilePositionArgumentFormat[];
extern void MapCursor_SetTilePosition(u32, u32);
s32 BattleScriptNative_SetMapCursorTilePosition(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetMapCursorTilePositionArgumentFormat, &a, &b);
    MapCursor_SetTilePosition(a & 0xff, b & 0xff);
    return 2;
}
