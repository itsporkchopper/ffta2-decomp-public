#include "types.h"
extern const char data_0211c54c[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
s32 ScriptBuiltin_SelectUnitWindowAndTrackUnit(void *self)
{
    s32 a;
    ScriptVm_ReadArguments(self, data_0211c54c, &a);
    Battle_SetUnitWindowSelectionFromUnit(a, 1);
    return 2;
}
