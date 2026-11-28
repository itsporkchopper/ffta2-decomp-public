#include "script_vm_native.h"
#include "types.h"
extern const char gScriptBuiltinDiscardArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_DiscardArgument(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinDiscardArgumentFormat, &a);
    return 2;
}
