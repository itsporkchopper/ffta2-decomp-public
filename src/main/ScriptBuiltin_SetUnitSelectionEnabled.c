#include "types.h"
extern const char gScriptBuiltinSetUnitSelectionEnabledArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetUnitSelectionEnabled(s32 a);
s32 ScriptBuiltin_SetUnitSelectionEnabled(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSetUnitSelectionEnabledArgumentFormat, &a);
    Battle_SetUnitSelectionEnabled(a);
    return 2;
}
