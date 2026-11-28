#include "types.h"
extern const char gScriptBuiltinSelectUnitWindowAndTrackUnitArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
s32 ScriptBuiltin_SelectUnitWindowAndTrackUnit(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSelectUnitWindowAndTrackUnitArgumentFormat, &a);
    Battle_SetUnitWindowSelectionFromUnit(a, 1);
    return 2;
}
