#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x20c]; s32 floatResultBits; } S;
extern const char gScriptBuiltinSqrtArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 _fsqrt(s32);
s32 ScriptBuiltin_GetSquareRoot(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 valueBits;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSqrtArgumentFormat, &valueBits);
    vmView->floatResultBits = _fsqrt(valueBits);
    return 2;
}
