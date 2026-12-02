#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinFindAdjacentGeneratedReplacementTargetArgumentFormatStorage[];
extern s32 Unit_FindAdjacentGeneratedReplacementTarget(s32);
s32 ScriptBuiltin_FindAdjacentGeneratedReplacementTarget(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindAdjacentGeneratedReplacementTargetArgumentFormatStorage, &a);
    vmView->intResult = Unit_FindAdjacentGeneratedReplacementTarget(a);
    return 2;
}
