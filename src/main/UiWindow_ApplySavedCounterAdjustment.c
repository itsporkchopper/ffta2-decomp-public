#include "save_data.h"

extern u8 *SaveData_GetUnitRosterBase(void);
extern void SaveData_AdjustByteCounterZero(s32 counterDelta);
extern void SaveData_AdjustByteCounterOne(s32 counterDelta);
extern void SaveData_AdjustByteCounterTwo(s32 counterDelta);
extern void SaveData_AdjustByteCounterThree(s32 counterDelta);

void UiWindow_ApplySavedCounterAdjustment(u8 *adjustmentRecord, u32 counterIndex)
{
    u8 adjustMode;
    u8 operand;
    s32 counterDelta;
    u32 currentCounterValue;

    switch (counterIndex) {
    case 0:
        adjustMode = adjustmentRecord[0xb];
        operand = adjustmentRecord[0xc];
        currentCounterValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[0];
        break;
    case 1:
        adjustMode = adjustmentRecord[0xd];
        operand = adjustmentRecord[0xe];
        currentCounterValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[1];
        break;
    case 2:
        adjustMode = adjustmentRecord[0xf];
        operand = adjustmentRecord[0x10];
        currentCounterValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[2];
        break;
    case 3:
        adjustMode = adjustmentRecord[0x11];
        operand = adjustmentRecord[0x12];
        currentCounterValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[3];
        break;
    }
    switch (adjustMode) {
    case 0:
        counterDelta = operand - currentCounterValue;
        break;
    case 1:
        counterDelta = operand;
        break;
    case 2:
        counterDelta = -operand;
        break;
    }
    switch (counterIndex) {
    case 0:
        SaveData_AdjustByteCounterZero(counterDelta);
        break;
    case 1:
        SaveData_AdjustByteCounterOne(counterDelta);
        break;
    case 2:
        SaveData_AdjustByteCounterTwo(counterDelta);
        break;
    case 3:
        SaveData_AdjustByteCounterThree(counterDelta);
        break;
    }
}
