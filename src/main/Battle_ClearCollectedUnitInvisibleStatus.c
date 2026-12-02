#include "types.h"
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern void Unit_SetFlag(u32, u32, u32);
void Battle_ClearCollectedUnitInvisibleStatus(void)
{
    u32 nonKoUnits[12];
    s32 nonKoUnitCount = UnitList_CollectUnits(5, 0, nonKoUnits, 0xc);
    s32 i = 0;
    goto cond;
body:
    Unit_SetFlag(nonKoUnits[i], 0xe, 0);
    i++;
cond:
    if (i < nonKoUnitCount) goto body;
}
