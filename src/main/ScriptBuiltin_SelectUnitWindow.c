#include "types.h"
extern const char data_0211c5a4[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
s32 ScriptBuiltin_SelectUnitWindow(void *self)
{
    s32 a;
    ScriptVm_ReadArguments(self, data_0211c5a4, &a);
    Battle_SetUnitWindowSelectionFromUnit(a, 0);
    return 2;
}
