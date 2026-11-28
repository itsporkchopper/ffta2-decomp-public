#include "types.h"
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern void MapCursor_SetTilePosition(u32, u32);
extern const u8 gScriptBuiltinSetMapCursorTilePositionArgumentFormat[];
s32 ScriptBuiltin_SetMapCursorTilePosition(void *self, u32 functionId)
{
    u32 a;
    u32 b;
    ScriptVm_ReadArguments(self, gScriptBuiltinSetMapCursorTilePositionArgumentFormat, &a, &b);
    MapCursor_SetTilePosition((u8)a, (u8)b);
    return 2;
}
