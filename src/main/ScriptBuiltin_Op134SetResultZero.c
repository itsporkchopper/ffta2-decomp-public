#include "types.h"
#include "script_vm.h"
s32 ScriptBuiltin_Op134SetResultZero(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    self->intResult = 0;
    return 2;
}
