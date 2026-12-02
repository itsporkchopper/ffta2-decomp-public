#include "save_data.h"

extern u8 *SaveData_GetUnitRosterBase(void);

BOOL ClanPub_AreCappedThresholdsMet(u16 *thresholds, s32 adjustment, s32 valueCap)
{
    s32 cappedValue;
    cappedValue = adjustment + SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[0];
    if (cappedValue > valueCap) cappedValue = valueCap;
    if (cappedValue < thresholds[0]) return 0;
    cappedValue = adjustment + SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[1];
    if (cappedValue > valueCap) cappedValue = valueCap;
    if (cappedValue < thresholds[1]) return 0;
    cappedValue = adjustment + SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[2];
    if (cappedValue > valueCap) cappedValue = valueCap;
    if (cappedValue < thresholds[2]) return 0;
    cappedValue = adjustment + SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[3];
    if (cappedValue > valueCap) cappedValue = valueCap;
    if (cappedValue < thresholds[3]) return 0;
    return 1;
}
