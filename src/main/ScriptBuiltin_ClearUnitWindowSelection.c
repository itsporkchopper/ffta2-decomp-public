#include "types.h"
extern void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection);
s32 ScriptBuiltin_ClearUnitWindowSelection(void *vmContext, u32 functionId)
{
    Battle_SetUnitWindowSelectionFromUnit(0, 1);
    return 2;
}
