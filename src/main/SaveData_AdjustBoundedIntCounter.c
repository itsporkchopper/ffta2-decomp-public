#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
s32 SaveData_AdjustBoundedIntCounter(s32 counterDelta)
{
    u8 *unitRosterBase = SaveData_GetUnitRosterBase();
    s32 newGil = (s32)SAVE_MAIN_BLOCK_FROM_ROSTER(unitRosterBase)->gil + counterDelta;
    s32 overflowAmount = 0;
    if (newGil > 99999999) {
        overflowAmount = newGil - 99999999;
        newGil = 99999999;
    } else if (newGil < 0) {
        overflowAmount = newGil;
        newGil = 0;
    }
    SAVE_MAIN_BLOCK_FROM_ROSTER(unitRosterBase)->gil = newGil;
    return overflowAmount;
}
