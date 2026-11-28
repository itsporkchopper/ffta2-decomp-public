#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x2d8]; u8 f2d8; } S;
extern const char gScriptBuiltinDiscardTwoArgumentsFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_DiscardTwoArguments(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    if (vmView->f2d8 != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinDiscardTwoArgumentsFormat, &a, &b);
    return 2;
}
