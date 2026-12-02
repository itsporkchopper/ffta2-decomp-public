#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 SaveData_AdjustBoundedByteCounter(u8 *p, s32 d);
s32 SaveData_AdjustByteCounterThree(s32 counterDelta)
{
    return SaveData_AdjustBoundedByteCounter(SAVE_ROSTER_FIELD_ADDRESS(SaveData_GetUnitRosterBase(), byteCounters[3]), counterDelta);
}
