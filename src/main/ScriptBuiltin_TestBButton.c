#include "script_vm_native.h"
#include "pad.h"
#include "script_vm.h"
extern const char gScriptBuiltinBButtonQueryArgumentFormat[];




s32 ScriptBuiltin_TestBButton(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBButtonQueryArgumentFormat, &a);
    switch (a) {
    case 0:
        vmView->intResult = (Pad_GetPressed() & 2) != 0;
        break;
    case 1:
        vmView->intResult = (Pad_GetHeld() & 2) != 0;
        break;
    case 2:
        vmView->intResult = (Pad_GetRepeat() & 2) != 0;
        break;
    default:
        vmView->intResult = (Pad_GetReleased() & 2) != 0;
        break;
    }
    return 2;
}
