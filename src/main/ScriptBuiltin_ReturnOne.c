#include "script_vm.h"
s32 ScriptBuiltin_ReturnOne(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    self->intResult = 1;
    return 2;
}
