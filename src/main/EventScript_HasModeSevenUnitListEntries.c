#include "types.h"
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, s32 out, s32 max);
s32 EventScript_HasModeSevenUnitListEntries(void)
{
    return UnitList_CollectUnits(7, 0, 0, 0x18) != 0;
}
