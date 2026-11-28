#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinSetMapCursorModeReturningPreviousArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(u32);
s32 ScriptBuiltin_SetMapCursorModeReturningPrevious(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    u32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetMapCursorModeReturningPreviousArgumentFormat, &a);
    vmView->f208 = MapCursor_GetMode();
    MapCursor_SetMode((u8)a);
    return 2;
}
