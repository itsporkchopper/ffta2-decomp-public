#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
s32 SaveData_AdjustChargeAmountClamped(s32 chargeDelta)
{
    u8 *unitRosterBase = SaveData_GetUnitRosterBase();
    s16 newChargeAmount = (s16)SAVE_MAIN_BLOCK_FROM_ROSTER(unitRosterBase)->chargeAmount + chargeDelta;
    s32 overflowAmount = 0;
    if (newChargeAmount > 9999) {
        overflowAmount = (s16)(newChargeAmount - 9999);
        newChargeAmount = 9999;
    } else if (newChargeAmount < 0) {
        overflowAmount = newChargeAmount;
        newChargeAmount = 0;
    }
    SAVE_MAIN_BLOCK_FROM_ROSTER(unitRosterBase)->chargeAmount = newChargeAmount;
    return overflowAmount;
}
