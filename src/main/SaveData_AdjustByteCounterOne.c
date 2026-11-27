#include "types.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 SaveData_AdjustBoundedByteCounter(u8 *p, s32 d);
s32 SaveData_AdjustByteCounterOne(s32 d)
{
    return SaveData_AdjustBoundedByteCounter(SaveData_GetUnitRosterBase() + 0xe5 + 0x2500, d);
}
