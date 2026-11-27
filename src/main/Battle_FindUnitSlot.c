#include "types.h"
extern s32 func_0205d5d0(void);
extern u32 Battle_GetUnitTableEntry(s32 i);
extern s32 Battle_FindNextOccupiedUnitSlot(s32 i);
s32 Battle_FindUnitSlot(u32 v)
{
    s32 i = func_0205d5d0();
    goto cond;
body:
    if (v == Battle_GetUnitTableEntry(i)) return i;
    i = Battle_FindNextOccupiedUnitSlot(i);
cond:
    if (i >= 0) goto body;
    return -1;
}
