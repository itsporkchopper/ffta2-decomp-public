#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinIsUnitEligibleForCommandLoopSelectionArgumentFormatStorage[];
extern s32 Unit_IsEligibleForCommandLoopSelection(s32 a);
s32 ScriptBuiltin_IsUnitEligibleForCommandLoopSelection(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinIsUnitEligibleForCommandLoopSelectionArgumentFormatStorage, &a);
    self->intResult = Unit_IsEligibleForCommandLoopSelection(a);
    return 2;
}
