#include "types.h"
#include "script_vm.h"
s32 ScriptBuiltin_Op16BSetResultZero(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = 0;
    return 2;
}
