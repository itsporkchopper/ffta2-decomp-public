#include "types.h"
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern void func_020a0798(u8);
extern const u8 gScriptBuiltinSetMapCursorModeFromBooleanArgumentFormat[];
s32 ScriptBuiltin_SetMapCursorModeFromBoolean(void *self)
{
    u32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSetMapCursorModeFromBooleanArgumentFormat, &a);
    func_020a0798(a != 0);
    return 2;
}
