#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSetUnitSelectionEnabledArgumentFormat[];
extern void Battle_SetUnitSelectionEnabled(s32 enabled);
s32 ScriptBuiltin_SetUnitSelectionEnabled(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSetUnitSelectionEnabledArgumentFormat, &a);
    Battle_SetUnitSelectionEnabled(a);
    return 2;
}
