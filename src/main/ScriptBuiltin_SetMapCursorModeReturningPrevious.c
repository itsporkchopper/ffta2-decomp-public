#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinSetMapCursorModeReturningPreviousArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 MapCursor_GetMode(void);
extern void func_020a0798(u32);
s32 ScriptBuiltin_SetMapCursorModeReturningPrevious(S *s)
{
    u32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinSetMapCursorModeReturningPreviousArgumentFormat, &a);
    s->f208 = MapCursor_GetMode();
    func_020a0798((u8)a);
    return 2;
}
