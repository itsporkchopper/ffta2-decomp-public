#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSqrtArgumentFormat[];
extern s32 _fsqrt(s32);
s32 ScriptBuiltin_GetSquareRoot(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 valueBits;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSqrtArgumentFormat, &valueBits);
    vmView->floatResultBits = _fsqrt(valueBits);
    return 2;
}
