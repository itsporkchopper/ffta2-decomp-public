#include "types.h"
extern struct { u32 pad[1]; u32 rootAbilityId; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 messageId, s32 textAddressOut, s32 c);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 Unit_TestFlagSafe(u32 unit, s32 flagId);
extern u32 Unit_BuildFilteredLoadoutAbilityRows(s32 rowCapacity, u8 *outputRows, u32 unit, void *query);
extern u32 Unit_BuildAbilityRows(s32 rowCapacity, u8 *outputRows, u32 unit, void *query);
extern s32 Unit_UsesAlternateAbilityCostResource(u32 unit);
extern u32 BattleSlot_GetProperty(u32 battleSlot, s32 propertyId);
extern s32 SaveData_GetFlag(s32 saveFlagId);
extern void BitArray_Set(u8 *bitArray, s32 bitIndex, s32 bitValue);
extern void BattleMenu_DisableEntry(void *choiceHost, s32 choiceIndex);
typedef struct {
    u8 pad0[0x7c];
    u32 unit;
    u32 battleSlot;
    u8 pad1[0x5b0 - 0x84];
    u32 choiceArgument;
    u8 pad2[0x7da - 0x5b4];
    u16 secondaryResourceBudget;
    u16 primaryResourceBudget;
    u8 pad3[0x7e0 - 0x7de];
    u32 abilityRowCount : 8;
} BattleAbilityChoiceHostAccessView;
typedef struct {
    u32 configuredListLayoutMode;
    u8 pad4[0x1a - 4];
    u8 configuredVisibleRowCount;
    u8 pad1b[0x20 - 0x1b];
    u32 primaryTitleSelector;
    u8 pad24[0x2c - 0x24];
    u32 secondaryTextAlignmentMode;
    u8 columnGapPixels;
    u8 rightPaddingPixels;
    u8 pad32[0x34 - 0x32];
    u32 extraTextString;
} BattleAbilityChoiceListConfigPrefixView;
typedef struct {
    u32 abilityGroupId : 8;
    u32 b1 : 8;
    u32 loadoutFilterMode : 8;
    u32 f24 : 1;
    u32 f25 : 1;
} BattleAbilityChoiceQueryView;
typedef struct {
    u16 abilityId;
    u8 pad[2];
    u8 costOrItemCount : 8;
    u8 hasBaseCost : 1;
    u8 k1 : 1;
    u8 showCostOrItemCount : 1;
    u8 k3 : 1;
    u8 disabled : 1;
    u8 pad2[2];
} BattleAbilityChoiceRowView;
typedef struct {
    u8 pad[0x400];
    u8 secondaryValuesAreNumeric : 1;
} BattleChoiceNumericFlagBiasedView;
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 BattleMenu_BuildAbilityChoicesByMode(BattleAbilityChoiceHostAccessView *choiceHost, BattleAbilityChoiceListConfigPrefixView *listConfiguration, u8 *choiceListData, s32 mode)
{
    BattleAbilityChoiceRowView *abilityRow;
    u8 *abilityRows;
    BattleAbilityChoiceQueryView rowQuery;
    s32 sp4;
    s32 availableCostResource;
    s32 abilityRowIndex;
    s32 choiceCount;
    s32 buildMode;
    s32 usesAlternateCostResource;
    u8 *s3;
    buildMode = mode;
    abilityRows = (u8 *)choiceHost + 0x5c4;
    sp4 = Unit_TestFlagSafe(choiceHost->unit, 0x1c);
    choiceCount = 0;
    availableCostResource = choiceHost->secondaryResourceBudget;
    listConfiguration->configuredListLayoutMode = choiceCount;
    usesAlternateCostResource = choiceCount;
    MI_CpuFill8(&rowQuery, 0, 4);
    rowQuery.f24 = 1;
    rowQuery.f25 = 0;
    rowQuery.b1 = 3;
    switch (buildMode) {
    case 1:
        rowQuery.loadoutFilterMode = 1;
        choiceHost->abilityRowCount = Unit_BuildFilteredLoadoutAbilityRows(0x40, abilityRows, choiceHost->unit, &rowQuery);
        listConfiguration->configuredListLayoutMode = 2;
        listConfiguration->extraTextString = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
        break;
    case 0:
        rowQuery.abilityGroupId = choiceHost->choiceArgument;
        choiceHost->abilityRowCount = Unit_BuildAbilityRows(0x40, abilityRows, choiceHost->unit, &rowQuery);
        listConfiguration->configuredListLayoutMode = 2;
        listConfiguration->extraTextString = Msg_GetString((u16)(choiceHost->choiceArgument + 0x7d0), 0, 0);
        break;
    case 2:
        rowQuery.loadoutFilterMode = 0;
        choiceHost->abilityRowCount = Unit_BuildFilteredLoadoutAbilityRows(0x40, abilityRows, choiceHost->unit, &rowQuery);
        listConfiguration->configuredListLayoutMode = 2;
        listConfiguration->extraTextString = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
        break;
    }
    if (Unit_UsesAlternateAbilityCostResource(choiceHost->unit) != 0) {
        availableCostResource = choiceHost->primaryResourceBudget;
        usesAlternateCostResource = 1;
    }
    abilityRowIndex = 0;
    goto cond;
body:
    {
        s3 = (u8 *)choiceHost + 0x3c4;
        abilityRow = (BattleAbilityChoiceRowView *)((u8 *)choiceHost + 0x1c4 + 0x400) + abilityRowIndex;
        *(u32 *)(choiceListData + choiceCount * 4 + 4) = Msg_GetString((u16)(abilityRow->abilityId + 0x3b8 + 0x800), 0, 0);
        *(u16 *)(choiceListData + choiceCount * 2 + 0x408) = abilityRowIndex + 10;
        if (abilityRow->showCostOrItemCount) {
            listConfiguration->secondaryTextAlignmentMode = 2;
            listConfiguration->columnGapPixels = 8;
            listConfiguration->rightPaddingPixels = 0;
            {
                u32 costOrItemCount = abilityRow->costOrItemCount;
                ((BattleChoiceNumericFlagBiasedView *)(choiceListData + 0x10c))->secondaryValuesAreNumeric = 1;
                *(u32 *)(choiceListData + choiceCount * 4 + 0x204) = costOrItemCount;
                if (costOrItemCount == 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
            }
        }
        if (usesAlternateCostResource) {
            if (abilityRow->disabled || (abilityRow->hasBaseCost && availableCostResource <= abilityRow->costOrItemCount)) BattleMenu_DisableEntry(choiceHost, choiceCount);
        } else {
            if (abilityRow->disabled || (abilityRow->hasBaseCost && availableCostResource < abilityRow->costOrItemCount)) BattleMenu_DisableEntry(choiceHost, choiceCount);
        }
        if (!abilityRow->k1 && sp4 != 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
        if (abilityRow->k3) {
            /* mwcc emits ARM register LSL using the low8 count bits, zero for32..255. */
            if (BattleSlot_GetProperty(choiceHost->battleSlot, 0x38) & (1 << ((u16)abilityRow->abilityId - 0x289))) BattleMenu_DisableEntry(choiceHost, choiceCount);
        }
        if (SaveData_GetFlag(0x33) != 0 && abilityRow->abilityId != 0x3f) BitArray_Set(s3 + 0x400, choiceCount, 1);
        choiceCount++;
        abilityRowIndex++;
    }
cond:
    if (abilityRowIndex < choiceHost->abilityRowCount) goto body;
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->configuredVisibleRowCount = choiceCount > 5 ? 5 : choiceCount;
    return choiceCount;
}
