#pragma opt_lifetimes off
#include "types.h"
typedef struct { u16 itemId; u8 requiredCount; } MenuWidgetItemRequirement;
typedef struct { u8 savedValueIndex, requiredValue; } MenuWidgetValueRequirement;
typedef struct {
    u8 f0;
    u32 f4;
    u8 itemRequirementCount;
    MenuWidgetItemRequirement itemRequirements[2];
    u8 valueRequirementCount;
    MenuWidgetValueRequirement valueRequirements[4];
    u8 group2Count;
    u8 group2Values[2];
} MenuWidgetEntryGroupDataStorage;
extern u32 (data_ov007_02142970[]);
extern u8 *SystemData_GetMenuEntryDefinition(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 MenuWidget_GetEntryRequiredAmount(u32 a, u32 b);
extern u32 MenuWidget_ClassifyEntryGroupDeficits(MenuWidgetEntryGroupDataStorage *r);
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 Inventory_GetOwnedMinusEquippedCount(u32 a);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
u32 MenuWidget_BuildEntryGroupDisplayData(u32 entryId, void *out, s32 filterForCurrentState)
{
    MenuWidgetEntryGroupDataStorage displayData;
    u8 valueBuffer[4];
    u16 itemIds[2];
    u8 requiredItemCounts[2];
    u8 group2Values[2];
    u8 *entryMetadata;
    u32 resultCode;
    signed long entryIndex;
    s32 shiftIndex;
    u32 unmetCount, nonzeroValueCount;

    entryMetadata = SystemData_GetMenuEntryDefinition(entryId);
    MI_CpuFill8(&displayData, 0, 0x20);
    if (entryMetadata[0] == 4) displayData.f0 = 1;
    displayData.f4 = MenuWidget_GetEntryRequiredAmount(entryId, data_ov007_02142970[1]);
    displayData.itemRequirementCount = 0;
    entryIndex = 0;
    itemIds[0] = *(u16 *)(entryMetadata + 0x14);
    itemIds[1] = *(u16 *)(entryMetadata + 0x18);
    requiredItemCounts[0] = entryMetadata[0x16];
    requiredItemCounts[1] = entryMetadata[0x1a];
    for (; entryIndex < 2; entryIndex++) {
        if (requiredItemCounts[entryIndex] != 0) {
            displayData.itemRequirements[displayData.itemRequirementCount].itemId = itemIds[entryIndex];
            displayData.itemRequirements[displayData.itemRequirementCount].requiredCount = requiredItemCounts[entryIndex];
            displayData.itemRequirementCount++;
        }
    }
    displayData.valueRequirementCount = 0;
    entryIndex = 0;
    valueBuffer[0] = entryMetadata[0x1c];
    valueBuffer[1] = entryMetadata[0x1d];
    valueBuffer[2] = entryMetadata[0x1e];
    valueBuffer[3] = entryMetadata[0x1f];
    for (; (u32)entryIndex < 4; entryIndex++) {
        displayData.valueRequirements[displayData.valueRequirementCount].savedValueIndex = entryIndex;
        displayData.valueRequirements[displayData.valueRequirementCount].requiredValue = valueBuffer[entryIndex];
        displayData.valueRequirementCount++;
        if (displayData.valueRequirementCount == 4) break;
    }
    displayData.group2Count = 0;
    entryIndex = 0;
    group2Values[0] = entryMetadata[0x2f];
    group2Values[1] = entryMetadata[0x30];
    for (; entryIndex < 2; entryIndex++) {
        if (group2Values[entryIndex] != 0) {
            displayData.group2Values[displayData.group2Count] = group2Values[entryIndex];
            displayData.group2Count++;
        }
    }
    resultCode = MenuWidget_ClassifyEntryGroupDeficits(&displayData);
    if (filterForCurrentState != 0) {
        (displayData.f0 == 1) ? (entryIndex = *(u16 *)(SaveData_GetUnitRosterBase() + 0x25e0)) : (entryIndex = *(s32 *)(SaveData_GetUnitRosterBase() + 0x25dc));
        if (entryIndex >= (s32)displayData.f4) displayData.f4 = -1;
        unmetCount = 0;
        for (entryIndex = displayData.itemRequirementCount - 1; entryIndex >= 0; entryIndex--) {
            if (Inventory_GetOwnedMinusEquippedCount(displayData.itemRequirements[entryIndex].itemId) >= displayData.itemRequirements[entryIndex].requiredCount) {
                for (shiftIndex = entryIndex; shiftIndex < displayData.itemRequirementCount - 1; shiftIndex++) {
                    displayData.itemRequirements[shiftIndex].itemId = (displayData.itemRequirements + 1)[shiftIndex].itemId;
                    displayData.itemRequirements[shiftIndex].requiredCount = (displayData.itemRequirements + 1)[shiftIndex].requiredCount;
                }
            } else {
                unmetCount = (u8)(unmetCount + 1);
            }
        }
        displayData.itemRequirementCount = unmetCount;
        valueBuffer[0] = SaveData_GetUnitRosterBase()[0x25e4];
        valueBuffer[1] = SaveData_GetUnitRosterBase()[0x25e5];
        valueBuffer[2] = SaveData_GetUnitRosterBase()[0x25e6];
        valueBuffer[3] = SaveData_GetUnitRosterBase()[0x25e7];
        nonzeroValueCount = unmetCount = 0;
        for (entryIndex = displayData.valueRequirementCount - 1; entryIndex >= 0; entryIndex--) {
            if (displayData.valueRequirements[entryIndex].requiredValue != 0) {
                nonzeroValueCount = (u8)(nonzeroValueCount + 1);
            } else {
                for (shiftIndex = entryIndex; shiftIndex < displayData.valueRequirementCount - 1; shiftIndex++) {
                    displayData.valueRequirements[shiftIndex].savedValueIndex = (displayData.valueRequirements + 1)[shiftIndex].savedValueIndex;
                    displayData.valueRequirements[shiftIndex].requiredValue = (displayData.valueRequirements + 1)[shiftIndex].requiredValue;
                }
            }
            if (valueBuffer[displayData.valueRequirements[entryIndex].savedValueIndex] < displayData.valueRequirements[entryIndex].requiredValue) unmetCount = (u8)(unmetCount + 1);
        }
        if (unmetCount == 0) nonzeroValueCount = 0;
        displayData.valueRequirementCount = nonzeroValueCount;
        displayData.group2Count = 0;
    }
    if (out != 0) MI_CpuCopy8(&displayData, out, 0x20);
    return resultCode;
}
