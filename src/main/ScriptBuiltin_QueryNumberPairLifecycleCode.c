#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern s32 UiWindow_GetNumberPairLifecycleCode(void);
s32 ScriptBuiltin_QueryNumberPairLifecycleCode(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    switch (UiWindow_GetNumberPairLifecycleCode()) {
    case 0:
        vmView->intResult = 0;
        break;
    case 1:
        vmView->intResult = 1;
    case 3:
        vmView->intResult = 2;
    case 4:
        vmView->intResult = 3;
    case 5:
        vmView->intResult = 4;
    }
    return 2;
}
