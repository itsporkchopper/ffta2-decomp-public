#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinIsUnitEligibleForCommandLoopSelectionArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Unit_IsEligibleForCommandLoopSelection(s32 a);
s32 ScriptBuiltin_IsUnitEligibleForCommandLoopSelection(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinIsUnitEligibleForCommandLoopSelectionArgumentFormatStorage, &a);
    self->f208 = Unit_IsEligibleForCommandLoopSelection(a);
    return 2;
}
