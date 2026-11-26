#include "types.h"
extern const char data_0211c554[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetUnitSelectionEnabled(s32 a);
s32 ScriptBuiltin_SetUnitSelectionEnabled(void *self)
{
    s32 a;
    ScriptVm_ReadArguments(self, data_0211c554, &a);
    Battle_SetUnitSelectionEnabled(a);
    return 2;
}
