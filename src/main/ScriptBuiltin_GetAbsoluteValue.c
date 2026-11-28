#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 intResult; } S;
extern const char gScriptBuiltinAbsArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 abs(s32);
s32 ScriptBuiltin_GetAbsoluteValue(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 value;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinAbsArgumentFormat, &value);
    vmView->intResult = abs(value);
    return 2;
}
