#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSetMapCursorModeReturningPreviousArgumentFormat[];
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(u32);
s32 ScriptBuiltin_SetMapCursorModeReturningPrevious(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetMapCursorModeReturningPreviousArgumentFormat, &a);
    vmView->intResult = MapCursor_GetMode();
    MapCursor_SetMode((u8)a);
    return 2;
}
