#include "types.h"
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern void MapCursor_SetMode(u8);
extern const u8 gScriptBuiltinSetMapCursorModeFromBooleanArgumentFormat[];
s32 ScriptBuiltin_SetMapCursorModeFromBoolean(void *self, u32 functionId)
{
    u32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSetMapCursorModeFromBooleanArgumentFormat, &a);
    MapCursor_SetMode(a != 0);
    return 2;
}
