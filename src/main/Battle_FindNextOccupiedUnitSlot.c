#include "types.h"
extern u32 *Battle_GetUnitTable(void);
s32 Battle_FindNextOccupiedUnitSlot(s32 i)
{
    u32 *unitTable = Battle_GetUnitTable();
    s32 j = i + 1;
    goto cond;
body:
    if (unitTable[j] != 0) return j;
    j++;
cond:
    if (j < 0x12) goto body;
    return -1;
}
