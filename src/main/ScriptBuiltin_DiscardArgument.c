#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinDiscardArgumentFormat[];
s32 ScriptBuiltin_DiscardArgument(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinDiscardArgumentFormat, &a);
    return 2;
}
