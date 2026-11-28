#include "types.h"
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern void Map_GetCursorTile(u8 *, u8 *);
extern const u8 gScriptBuiltinGetMapCursorTilePositionArgumentFormat[];
s32 ScriptBuiltin_GetMapCursorTilePosition(void *self, u32 functionId)
{
    u8 b1;
    u8 b0;
    u32 *p1;
    u32 *p2;
    ScriptVm_ReadArguments(self, gScriptBuiltinGetMapCursorTilePositionArgumentFormat, &p1, &p2);
    Map_GetCursorTile(&b1, &b0);
    *p1 = b1;
    *p2 = b0;
    return 2;
}
