#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinDiscardArgumentAndReturnZeroFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_DiscardArgumentAndReturnZero(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinDiscardArgumentAndReturnZeroFormat, &a);
    vmView->f208 = 0;
    return 2;
}
