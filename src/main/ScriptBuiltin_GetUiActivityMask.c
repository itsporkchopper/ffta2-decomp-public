#include "types.h"
#include "script_vm.h"
extern s32 UiWindow_GetSharedWindowActivityMask(void);
s32 ScriptBuiltin_GetUiActivityMask(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = UiWindow_GetSharedWindowActivityMask();
    return 2;
}
