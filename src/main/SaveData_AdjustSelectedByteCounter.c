#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern void SaveData_AdjustByteCounterZero(u32);
extern void SaveData_AdjustByteCounterOne(u32);
extern void SaveData_AdjustByteCounterTwo(u32);
extern void SaveData_AdjustByteCounterThree(u32);
s32 SaveData_AdjustSelectedByteCounter(u32 counterIndex, u32 counterDelta)
{
    u32 oldValue;
    u32 newValue;
    switch (counterIndex) {
    case 0:
        oldValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[0];
        SaveData_AdjustByteCounterZero(counterDelta);
        newValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[0];
        break;
    case 1:
        oldValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[1];
        SaveData_AdjustByteCounterOne(counterDelta);
        newValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[1];
        break;
    case 2:
        oldValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[2];
        SaveData_AdjustByteCounterTwo(counterDelta);
        newValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[2];
        break;
    case 3:
        oldValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[3];
        SaveData_AdjustByteCounterThree(counterDelta);
        newValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[3];
        break;
    default:
        return 0;
    }
    return oldValue != newValue;
}
