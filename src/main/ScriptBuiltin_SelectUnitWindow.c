#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSelectUnitWindowArgumentFormat[];
extern void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection);
s32 ScriptBuiltin_SelectUnitWindow(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSelectUnitWindowArgumentFormat, &a);
    Battle_SetUnitWindowSelectionFromUnit(a, 0);
    return 2;
}
