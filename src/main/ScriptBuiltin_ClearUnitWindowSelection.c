#include "types.h"
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
s32 ScriptBuiltin_ClearUnitWindowSelection(void *vmContext, u32 functionId)
{
    Battle_SetUnitWindowSelectionFromUnit(0, 1);
    return 2;
}
