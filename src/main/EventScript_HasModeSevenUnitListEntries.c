#include "types.h"
extern s32 UnitList_CollectUnits(s32 a, s32 b, s32 c, s32 d);
s32 EventScript_HasModeSevenUnitListEntries(void)
{
    return UnitList_CollectUnits(7, 0, 0, 0x18) != 0;
}
