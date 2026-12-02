#pragma opt_lifetimes off
#include "entry_data.h"
typedef struct { u16 itemId; u8 requiredCount; } MenuWidgetItemRequirement;
typedef struct { u8 savedValueIndex, requiredValue; } MenuWidgetValueRequirement;
typedef struct {
    u8 usesChargeAmount;
    u32 requiredAmount;
    u8 itemRequirementCount;
    MenuWidgetItemRequirement itemRequirements[2];
    u8 valueRequirementCount;
    MenuWidgetValueRequirement valueRequirements[4];
    u8 group2Count;
    u8 group2Values[2];
} MenuWidgetEntryGroupDataStorage;
extern u32 (gMenuWidgetResourceSource[]);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern s32 MenuWidget_GetEntryRequiredAmount(u32 entryId, u32 applyAmountAdjustments);
extern u32 MenuWidget_ClassifyEntryGroupDeficits(MenuWidgetEntryGroupDataStorage *requirements);
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 Inventory_GetOwnedMinusEquippedCount(u32 itemId);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
#include "save_data.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
u32 MenuWidget_BuildEntryGroupDisplayData(u32 entryId, void *displayDataOut, s32 filterForCurrentState)
{
    MenuWidgetEntryGroupDataStorage displayData;
    u8 comparisonValues[4];
    u16 itemIds[2];
    u8 requiredItemCounts[2];
    u8 group2Values[2];
    MenuEntryDefinition *entryMetadata;
    u32 unfilteredDeficitCode;
    signed long entryIndex;
    s32 compactionIndex;
    u32 unmetRequirementCount, nonzeroValueRequirementCount;

    entryMetadata = SystemData_GetMenuEntryDefinition(entryId);
    MI_CpuFill8(&displayData, 0, 0x20);
    if (entryMetadata->entryKind == 4) displayData.usesChargeAmount = 1;
    displayData.requiredAmount = MenuWidget_GetEntryRequiredAmount(entryId, gMenuWidgetResourceSource[1]);
    displayData.itemRequirementCount = 0;
    entryIndex = 0;
    itemIds[0] = entryMetadata->requiredItemId0;
    itemIds[1] = entryMetadata->requiredItemId1;
    requiredItemCounts[0] = entryMetadata->requiredItemCount0;
    requiredItemCounts[1] = entryMetadata->requiredItemCount1;
    for (; entryIndex < 2; entryIndex++) {
        if (requiredItemCounts[entryIndex] != 0) {
            displayData.itemRequirements[displayData.itemRequirementCount].itemId = itemIds[entryIndex];
            displayData.itemRequirements[displayData.itemRequirementCount].requiredCount = requiredItemCounts[entryIndex];
            displayData.itemRequirementCount++;
        }
    }
    displayData.valueRequirementCount = 0;
    entryIndex = 0;
    comparisonValues[0] = entryMetadata->evaluationThresholds[0];
    comparisonValues[1] = entryMetadata->evaluationThresholds[1];
    comparisonValues[2] = entryMetadata->evaluationThresholds[2];
    comparisonValues[3] = entryMetadata->evaluationThresholds[3];
    for (; (u32)entryIndex < 4; entryIndex++) {
        displayData.valueRequirements[displayData.valueRequirementCount].savedValueIndex = entryIndex;
        displayData.valueRequirements[displayData.valueRequirementCount].requiredValue = comparisonValues[entryIndex];
        displayData.valueRequirementCount++;
        if (displayData.valueRequirementCount == 4) break;
    }
    displayData.group2Count = 0;
    entryIndex = 0;
    group2Values[0] = entryMetadata->evaluationGroupIds[0];
    group2Values[1] = entryMetadata->evaluationGroupIds[1];
    for (; entryIndex < 2; entryIndex++) {
        if (group2Values[entryIndex] != 0) {
            displayData.group2Values[displayData.group2Count] = group2Values[entryIndex];
            displayData.group2Count++;
        }
    }
    unfilteredDeficitCode = MenuWidget_ClassifyEntryGroupDeficits(&displayData);
    if (filterForCurrentState != 0) {
        (displayData.usesChargeAmount == 1) ? (entryIndex = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->chargeAmount) : (entryIndex = (s32)SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil);
        if (entryIndex >= (s32)displayData.requiredAmount) displayData.requiredAmount = -1;
        unmetRequirementCount = 0;
        for (entryIndex = displayData.itemRequirementCount - 1; entryIndex >= 0; entryIndex--) {
            if (Inventory_GetOwnedMinusEquippedCount(displayData.itemRequirements[entryIndex].itemId) >= displayData.itemRequirements[entryIndex].requiredCount) {
                for (compactionIndex = entryIndex; compactionIndex < displayData.itemRequirementCount - 1; compactionIndex++) {
                    displayData.itemRequirements[compactionIndex].itemId = (displayData.itemRequirements + 1)[compactionIndex].itemId;
                    displayData.itemRequirements[compactionIndex].requiredCount = (displayData.itemRequirements + 1)[compactionIndex].requiredCount;
                }
            } else {
                unmetRequirementCount = (u8)(unmetRequirementCount + 1);
            }
        }
        displayData.itemRequirementCount = unmetRequirementCount;
        comparisonValues[0] = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[0];
        comparisonValues[1] = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[1];
        comparisonValues[2] = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[2];
        comparisonValues[3] = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->byteCounters[3];
        nonzeroValueRequirementCount = unmetRequirementCount = 0;
        for (entryIndex = displayData.valueRequirementCount - 1; entryIndex >= 0; entryIndex--) {
            if (displayData.valueRequirements[entryIndex].requiredValue != 0) {
                nonzeroValueRequirementCount = (u8)(nonzeroValueRequirementCount + 1);
            } else {
                for (compactionIndex = entryIndex; compactionIndex < displayData.valueRequirementCount - 1; compactionIndex++) {
                    displayData.valueRequirements[compactionIndex].savedValueIndex = (displayData.valueRequirements + 1)[compactionIndex].savedValueIndex;
                    displayData.valueRequirements[compactionIndex].requiredValue = (displayData.valueRequirements + 1)[compactionIndex].requiredValue;
                }
            }
            if (comparisonValues[displayData.valueRequirements[entryIndex].savedValueIndex] < displayData.valueRequirements[entryIndex].requiredValue) unmetRequirementCount = (u8)(unmetRequirementCount + 1);
        }
        if (unmetRequirementCount == 0) nonzeroValueRequirementCount = 0;
        displayData.valueRequirementCount = nonzeroValueRequirementCount;
        displayData.group2Count = 0;
    }
    if (displayDataOut != 0) MI_CpuCopy8(&displayData, displayDataOut, 0x20);
    return unfilteredDeficitCode;
}
