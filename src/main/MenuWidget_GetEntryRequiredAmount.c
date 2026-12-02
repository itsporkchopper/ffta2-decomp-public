#include "entry_data.h"
#include "item_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 ItemMenu_IsAuctionPriceAdjustmentActive(void);
extern float _ffltu(u32 v); extern u32 _ffixu(float v);
#include "save_data.h"
u32 MenuWidget_GetEntryRequiredAmount(u32 entryId, s32 applyAdjustments)
{
    MenuEntryDefinition *entryDefinition;
    float adjustmentMultiplier;
    u32 requiredAmount;
    u32 entryType;
    AdjustmentRecord *adjustmentRecord;
    float scaledAmount;
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0) return 0;
    entryType = entryDefinition->entryKind;
    if (entryType == 4) requiredAmount = entryDefinition->requiredAmountUnits * 10; else requiredAmount = entryDefinition->requiredAmountUnits * 100;
    if (requiredAmount > 9999) requiredAmount = 9999;
    if (entryType == 4) return requiredAmount;
    if (requiredAmount == 0) return 0;
    if (applyAdjustments != 0) {
        adjustmentMultiplier = 1.0f;
        if (SystemData_GetTable(SYSTEM_DATA_ADJUSTMENT) != 0) {
            adjustmentRecord = SystemData_GetAdjustmentRecord(SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->counterAdjustmentRecordId);
            if (adjustmentRecord->feeDiscountPercent != 0) {
                adjustmentMultiplier = (float)(100 - adjustmentRecord->feeDiscountPercent) / 100.0f;
            }
        }
        if (ItemMenu_IsAuctionPriceAdjustmentActive() != 0) adjustmentMultiplier *= 0.5f;
        if (adjustmentMultiplier != 1.0f) {
            scaledAmount = _ffltu(requiredAmount);
            scaledAmount *= adjustmentMultiplier;
            requiredAmount = _ffixu(scaledAmount);
            if (requiredAmount == 0) requiredAmount = 1;
        }
    }
    return requiredAmount;
}
