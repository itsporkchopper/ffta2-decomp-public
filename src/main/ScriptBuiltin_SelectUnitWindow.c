#include "types.h"
extern const char gScriptBuiltinSelectUnitWindowArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
s32 ScriptBuiltin_SelectUnitWindow(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSelectUnitWindowArgumentFormat, &a);
    Battle_SetUnitWindowSelectionFromUnit(a, 0);
    return 2;
}
