#include "types.h"
extern s32 Battle_FindFirstOccupiedUnitSlot(void);
extern u32 Battle_GetUnitTableEntry(s32 i);
extern s32 Battle_FindNextOccupiedUnitSlot(s32 i);
s32 Battle_FindUnitSlot(u32 unit)
{
    s32 i = Battle_FindFirstOccupiedUnitSlot();
    goto cond;
body:
    if (unit == Battle_GetUnitTableEntry(i)) return i;
    i = Battle_FindNextOccupiedUnitSlot(i);
cond:
    if (i >= 0) goto body;
    return -1;
}
