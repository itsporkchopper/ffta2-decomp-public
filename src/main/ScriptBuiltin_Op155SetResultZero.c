#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
s32 ScriptBuiltin_Op155SetResultZero(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = 0;
    return 2;
}
