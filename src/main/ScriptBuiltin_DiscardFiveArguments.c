#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinDiscardFiveArgumentsFormat[];
s32 ScriptBuiltin_DiscardFiveArguments(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c, d, e;
    if (vmView->f2d8 != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinDiscardFiveArgumentsFormat, &a, &b, &c, &d, &e);
    return 2;
}
