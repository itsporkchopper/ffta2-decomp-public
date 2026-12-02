#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSelectUnitWindowAndTrackUnitArgumentFormat[];
extern void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection);
s32 ScriptBuiltin_SelectUnitWindowAndTrackUnit(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSelectUnitWindowAndTrackUnitArgumentFormat, &a);
    Battle_SetUnitWindowSelectionFromUnit(a, 1);
    return 2;
}
