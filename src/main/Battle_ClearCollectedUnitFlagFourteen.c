#include "types.h"
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern void Unit_SetFlag(u32, u32, u32);
void Battle_ClearCollectedUnitFlagFourteen(void)
{
    u32 buf[12];
    s32 n = UnitList_CollectUnits(5, 0, buf, 0xc);
    s32 i = 0;
    goto cond;
body:
    Unit_SetFlag(buf[i], 0xe, 0);
    i++;
cond:
    if (i < n) goto body;
}
