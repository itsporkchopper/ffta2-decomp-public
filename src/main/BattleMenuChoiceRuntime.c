#include "battle_menu_choice_builder.h"
#include "ability_data.h"
#include "pad.h"
#include "save_data.h"
#include "battle_menu_choice.h"
typedef struct {
    u16 choiceValue;
    u16 remainingRecordBytes;
} BattleMenuRememberedValueView;

typedef struct {
    u8 displayRow;
    u8 remainingRecordBytes[3];
} BattleMenuRememberedRowView;

typedef struct {
    u16 abilityId;
    u16 abilityEntryIndex;
    u32 rootAbilityId;
} BattleMenuRetainedAbilityChoiceView;

typedef struct {
    BattleMenuChoiceHost *choiceHost;
    u32 currentTextRequestEnabled;
    BattleMenuRetainedAbilityChoiceView retainedChoice;
    BattleMenuChoiceResult result;
    BattleMenuChoiceConfiguration configuration;
} BattleMenuChoiceRuntimeStorage;

// linker-alias: gBattleMenuCurrentTextRequestEnabled gBattleMenuChoiceHost 0x4 .bss
// linker-alias: gBattleMenuRetainedChoiceState gBattleMenuChoiceHost 0x8 .bss
// linker-alias: gBattleMenuChoiceResult gBattleMenuChoiceHost 0x10 .bss
// linker-alias: gBattleMenuChoiceConfiguration gBattleMenuChoiceHost 0x20 .bss
BattleMenuChoiceRuntimeStorage gBattleMenuChoiceHost;
SYSTEM_DATA_ASSERT_SIZE(BattleMenuChoiceRuntimeStorage, 0x34);

extern s32 gBattleMenuCurrentTextRequestEnabled;
extern BattleMenuRetainedAbilityChoiceView gBattleMenuRetainedChoiceState;
extern BattleMenuChoiceResult gBattleMenuChoiceResult;
extern BattleMenuChoiceConfiguration gBattleMenuChoiceConfiguration;
extern BattleMenuRememberedValueView gBattleMenuFirstRememberedChoiceValue[];
extern BattleMenuRememberedRowView gBattleMenuFirstRememberedChoiceDisplayRow[];

extern s32 BattleMenu_MapAbilityKindToChoiceType(s32 abilityKind);
extern s32 BattleMenu_CreateChoiceHost(BattleMenuChoiceConfiguration *configuration);
extern u8 Unit_BuildAvailableItemList(void *unit, s32 itemCapacity, u16 *itemsOut, void *filter);

extern void MI_CpuFill8(void *p, s32 v, s32 n);
void BattleMenu_ResetChoiceState(void)
{
    MI_CpuFill8(gBattleMenuFirstRememberedChoiceValue, 0, 0x34);
    MI_CpuFill8(&gBattleMenuChoiceConfiguration, 0, 0x14);
    MI_CpuFill8(&gBattleMenuRetainedChoiceState, 0, 8);
}

extern void UiWindow_SetCurrentTextRequestEnabled(s32 enabled);
extern s32 HelpWindow_IsCreated(void);
extern SaveMenuOptionFlags *SaveData_GetMenuOptionFlags(void);
extern void UiWindow_ReplaceCurrentTextRequestMessage(u32 messageId);
static inline s32 z(s32 v) { switch (v) { default: return 0; case 0: return 1; } }
void BattleMenu_SetHelpTextRequest(void *unused, s32 useDirectMessageId, s32 abilityOrMessageId)
{
    AbilityDataRecord *abilityRecord;
    gBattleMenuCurrentTextRequestEnabled = 0;
    UiWindow_SetCurrentTextRequestEnabled(0);
    if (useDirectMessageId == 0) {
        if (abilityOrMessageId <= 0) return;
        gBattleMenuCurrentTextRequestEnabled = 1;
        abilityRecord = AbilityData_GetRecord(abilityOrMessageId);
        UiWindow_SetCurrentTextRequestEnabled(z(HelpWindow_IsCreated()));
        UiWindow_ReplaceCurrentTextRequestMessage(SaveData_GetMenuOptionFlags()->showAbilityHelpMessage != 0 ? abilityRecord->helpMessageId : (u16)(abilityOrMessageId + 0x3b8 + 0x800));
    } else {
        gBattleMenuCurrentTextRequestEnabled = 1;
        UiWindow_SetCurrentTextRequestEnabled(z(HelpWindow_IsCreated()));
        UiWindow_ReplaceCurrentTextRequestMessage((u16)abilityOrMessageId);
    }
}

extern u32 Msg_GetString(u32 messageId, s32 stringAddressOut, s32 out2);
extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern s32 SaveData_GetTileFlagsAtPosition(u32 tileX, u32 tileY);
extern s32 SaveData_GetTileFlagGridPrefixByte(s32 prefixIndex);
extern s32 Unit_CanResetMappedTypeAtCurrentTile(u32 unit);
extern s32 Unit_IsChocoboKnightWithAdjacentChocoboTarget(u32 unit);
extern s32 Unit_TestFlagSafe(u32 unit, s32 flagIndex);
extern s32 SaveData_GetFlag(s32 saveFlagId);
extern s32 BitArray_Test(u8 *bitArray, s32 bitIndex);
extern void BitArray_Set(u8 *bitArray, s32 bitIndex, s32 bitValue);
extern void BattleMenu_DisableEntry(BattleMenuChoiceHost *choiceHost, s32 choiceIndex);
static inline s32 either(u32 unit, s32 firstFlagIndex, s32 secondFlagIndex)
{
    if (Unit_TestFlagSafe(unit, firstFlagIndex) != 0 || Unit_TestFlagSafe(unit, secondFlagIndex) != 0) return 1;
    return 0;
}
s32 BattleMenu_BuildRootChoiceEntries(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    ObjListWindowCreateInfo *listConfiguration = (ObjListWindowCreateInfo *)configuration;
    ObjListWindowRowData *rowData = (ObjListWindowRowData *)choiceListData;
    s32 m;
    s32 choiceIndex;
    u8 tileChoiceCode;
    u8 tileX = 0;
    u32 unitForFlagTests;
    u8 tileY = 0;
    s32 optionalTileChoiceCount = 0;
    s32 hasTileChoice = 0;
    gBattleMenuCurrentTextRequestEnabled = 0;
    if (choiceHost->battleSlot != 0) {
        s32 tilePrefixIndex;
        s32 tilePrefixMessageOffset;
        Unit_GetTilePosition(choiceHost->unit, &tileX, &tileY);
        tileChoiceCode = (SaveData_GetTileFlagsAtPosition(tileX, tileY) >> 3) & 0xf;
        if (Unit_CanResetMappedTypeAtCurrentTile(choiceHost->unit) != 0) {
            tileChoiceCode = 0xd;
        } else if (Unit_IsChocoboKnightWithAdjacentChocoboTarget(choiceHost->unit) != 0) {
            tileChoiceCode = 0xe;
        }
        if (tileChoiceCode != 0) {
            choiceHost->tileChoiceCode = tileChoiceCode;
            rowData->primaryTexts[0] = Msg_GetString((u16)(tileChoiceCode + 0x4d + 0x2300), 0, 0);
            rowData->rowItemIds[0] = 1;
            hasTileChoice = 1;
        } else {
            tilePrefixIndex = (u8)(SaveData_GetTileFlagsAtPosition(tileX, tileY) & 7);
            if (tilePrefixIndex != 0) {
                choiceHost->tileChoiceCode = tilePrefixIndex;
                tilePrefixMessageOffset = SaveData_GetTileFlagGridPrefixByte(tilePrefixIndex);
                choiceHost->tilePrefixChoiceMode = 1;
                rowData->primaryTexts[0] = Msg_GetString((u16)(tilePrefixMessageOffset + 0x35c + 0x2000), 0, 0);
                rowData->rowItemIds[0] = 1;
                hasTileChoice = 1;
            }
        }
        if (hasTileChoice != 0) {
            if (Unit_TestFlagSafe(choiceHost->unit, 0xb) != 0 || Unit_TestFlagSafe(choiceHost->unit, 0x20) != 0 || Unit_TestFlagSafe(choiceHost->unit, 0xe) != 0) BattleMenu_DisableEntry(choiceHost, 0);
            if ((choiceHost->choiceControlFlags & 1) == 0) BitArray_Set(choiceHost->disabledChoiceBits, 0, 1);
            optionalTileChoiceCount++;
        }
    }
    rowData->primaryTexts[optionalTileChoiceCount] = Msg_GetString(0x2335, 0, 0);
    rowData->rowItemIds[optionalTileChoiceCount] = 2;
    if ((choiceHost->choiceControlFlags & 2) == 0) BitArray_Set(choiceHost->disabledChoiceBits, optionalTileChoiceCount, 1);
    unitForFlagTests = choiceHost->unit;
    if (either(unitForFlagTests, 0x1f, 0x46) != 0) BattleMenu_DisableEntry(choiceHost, optionalTileChoiceCount);
    *(u32 *)((u8 *)rowData->primaryTexts + (optionalTileChoiceCount + 1) * 4) = Msg_GetString(0x2336, 0, 0);
    rowData->rowItemIds[optionalTileChoiceCount + 1] = 3;
    if ((choiceHost->choiceControlFlags & 1) == 0) BitArray_Set(choiceHost->disabledChoiceBits, optionalTileChoiceCount + 1, 1);
    if (SaveData_GetFlag(0x32) != 0) BitArray_Set(choiceHost->disabledChoiceBits, optionalTileChoiceCount + 1, 1);
    if (Unit_TestFlagSafe(choiceHost->unit, 0xb) != 0 || Unit_TestFlagSafe(choiceHost->unit, 0x20) != 0) BattleMenu_DisableEntry(choiceHost, optionalTileChoiceCount + 1);
    *(u32 *)((u8 *)rowData->primaryTexts + (optionalTileChoiceCount + 2) * 4) = Msg_GetString(0x2337, 0, 0);
    rowData->rowItemIds[optionalTileChoiceCount + 2] = 4;
    if (SaveData_GetFlag(0x33) != 0) BitArray_Set(choiceHost->disabledChoiceBits, optionalTileChoiceCount + 2, 1);
    if (SaveData_GetFlag(0x32) != 0 && (choiceHost->choiceControlFlags & 2) != 0) BitArray_Set(choiceHost->disabledChoiceBits, optionalTileChoiceCount + 2, 1);
    listConfiguration->listLayoutMode = (optionalTileChoiceCount + 3) == 4;
    listConfiguration->primaryTitleSelector = 2;
    listConfiguration->visibleRowCount = optionalTileChoiceCount + 3;
    if (gBattleMenuFirstRememberedChoiceValue[choiceHost->choiceTypeIndex].choiceValue == 0) {
        gBattleMenuFirstRememberedChoiceValue[choiceHost->choiceTypeIndex].choiceValue = 2;
        gBattleMenuFirstRememberedChoiceDisplayRow[choiceHost->choiceTypeIndex].displayRow = 0;
    }
    choiceIndex = 0;
    goto cond;
body:
    if (optionalTileChoiceCount + 3 == 4 && choiceIndex == 0) goto next;
    if (BitArray_Test(choiceHost->disabledChoiceBits, choiceIndex) != 0) goto next;
    gBattleMenuFirstRememberedChoiceValue[choiceHost->choiceTypeIndex].choiceValue = rowData->rowItemIds[choiceIndex];
    gBattleMenuFirstRememberedChoiceDisplayRow[choiceHost->choiceTypeIndex].displayRow = 0;
    goto done;
next:
    choiceIndex++;
cond:
    if (choiceIndex < optionalTileChoiceCount + 3) goto body;
done:
    return optionalTileChoiceCount + 3;
}

extern void UiWindow_ReplaceAlternatingTextRequest(s32 messageId, void *textRequestParameters);
extern s32 MsgGroup_GetLoadState(s32 groupNumber);
extern void Msg_LoadGroup(s32 heapId, s32 groupNumber, s32 fromFront);
extern u32 Unit_GetDataProperty(u32 unit, s32 propertyId);
extern u32 Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 Unit_CountAbilityRows(u32 unit, void *query);
extern s32 Unit_HasResettableType(u32 unit);
extern s32 Unit_HasFixedLoadoutAbilityGroup(u32 a);
extern s32 Unit_GetEquippedItemAbilityGroupMask(u32 unit);
extern s32 Unit_PassesEquippedItemAbilityGroupAvailabilityGate(u32 a);
typedef struct {
    u32 abilityGroupId : 8;
    u32 b1 : 8;
    u32 b2 : 8;
    u32 f24 : 1;
    u32 f25 : 1;
} BattleMenuAbilityGroupQueryView;
static inline s32 nz(u32 v)
{
    switch (v) { default: return 1; case 0: return 0; }
}
s32 BattleMenu_BuildAbilityGroupChoices(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    ObjListWindowCreateInfo *listConfiguration = (ObjListWindowCreateInfo *)configuration;
    ObjListWindowRowData *rowData = (ObjListWindowRowData *)choiceListData;
    u8 textRequestParameters[12];
    BattleMenuAbilityGroupQueryView abilityRowQuery;
    u32 abilityGroupId;
    s32 choiceCount = 0;
    MI_CpuFill8(textRequestParameters, 0, 12);
    UiWindow_ReplaceAlternatingTextRequest(choiceCount, textRequestParameters);
    UiWindow_SetCurrentTextRequestEnabled(choiceCount);
    gBattleMenuCurrentTextRequestEnabled = choiceCount;
    MI_CpuFill8(&abilityRowQuery, choiceCount, 4);
    abilityRowQuery.f24 = 1;
    abilityRowQuery.f25 = 0;
    abilityRowQuery.b1 = 3;
    if (MsgGroup_GetLoadState(0x2f) == 0) {
        choiceHost->pendingMessageGroupIds[0] = 0x2f;
        Msg_LoadGroup(5, 0x2f, 1);
    }
    if (MsgGroup_GetLoadState(0x1e) == 0) {
        choiceHost->pendingMessageGroupIds[1] = 0x1e;
        Msg_LoadGroup(5, 0x1e, 1);
    }
    if (MsgGroup_GetLoadState(0x1f) == 0) {
        choiceHost->pendingMessageGroupIds[2] = 0x1f;
        Msg_LoadGroup(5, 0x1f, 1);
    }
    if (Unit_GetDataProperty(choiceHost->unit, 0x8f) == 0) {
        rowData->primaryTexts[0] = Msg_GetString(0xed7, 0, 0);
        rowData->rowItemIds[0] = 5;
        if (SaveData_GetFlag(0x33) != 0) BitArray_Set(choiceHost->disabledChoiceBits, 0, 1);
        choiceCount++;
    }
    abilityGroupId = Unit_GetProperty(choiceHost->unit, 0xa) & 0xff;
    if (abilityGroupId != 0) {
        rowData->primaryTexts[choiceCount] = Msg_GetString((u16)(abilityGroupId + 0x7d0), 0, 0);
        rowData->rowItemIds[choiceCount] = 6;
        abilityRowQuery.abilityGroupId = abilityGroupId;
        if (Unit_CountAbilityRows(choiceHost->unit, &abilityRowQuery) == 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
        choiceCount++;
    }
    abilityGroupId = Unit_GetProperty(choiceHost->unit, 0xb) & 0xff;
    if (abilityGroupId != 0) {
        rowData->primaryTexts[choiceCount] = Msg_GetString((u16)(abilityGroupId + 0x7d0), 0, 0);
        rowData->rowItemIds[choiceCount] = 7;
        abilityRowQuery.abilityGroupId = abilityGroupId;
        if (Unit_CountAbilityRows(choiceHost->unit, &abilityRowQuery) == 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
        if (Unit_HasResettableType(choiceHost->unit) != 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
        choiceCount++;
    }
    if (Unit_HasFixedLoadoutAbilityGroup(choiceHost->unit) != 0) {
        rowData->primaryTexts[choiceCount] = Msg_GetString(0x826, 0, 0);
        rowData->rowItemIds[choiceCount] = 8;
        abilityRowQuery.abilityGroupId = 0x56;
        if (Unit_CountAbilityRows(choiceHost->unit, &abilityRowQuery) == 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
        choiceCount++;
    }
    if (nz(Unit_GetEquippedItemAbilityGroupMask(choiceHost->unit))) {
        rowData->primaryTexts[choiceCount] = Msg_GetString(0x828, 0, 0);
        rowData->rowItemIds[choiceCount] = 9;
        if (Unit_PassesEquippedItemAbilityGroupAvailabilityGate(choiceHost->unit) == 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
        if (Unit_TestFlagSafe(choiceHost->unit, 0x21) != 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
        choiceCount++;
    }
    listConfiguration->extraText = Msg_GetString(0x2336, 0, 0);
    listConfiguration->listLayoutMode = 2;
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->visibleRowCount = choiceCount;
    return choiceCount;
}

extern u32 Unit_BuildFilteredLoadoutAbilityRows(s32 rowCapacity, BattleMenuAbilityChoiceRow *outputRows, u32 unit, void *query);
extern u32 Unit_BuildAbilityRows(s32 rowCapacity, BattleMenuAbilityChoiceRow *outputRows, u32 unit, void *query);
extern s32 Unit_UsesAlternateAbilityCostResource(u32 unit);
extern u32 BattleSlot_GetProperty(u32 battleSlot, s32 propertyId);
typedef struct {
    u32 abilityGroupId : 8;
    u32 b1 : 8;
    u32 loadoutFilterMode : 8;
    u32 f24 : 1;
    u32 f25 : 1;
} BattleAbilityChoiceQueryView;
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 BattleMenu_BuildAbilityChoicesByMode(BattleMenuChoiceHost *choiceHost, ObjListWindowCreateInfo *listConfiguration, ObjListWindowRowData *rowData, s32 mode)
{
    BattleMenuAbilityChoiceRow *abilityRow;
    BattleMenuAbilityChoiceRow *abilityRows;
    BattleAbilityChoiceQueryView rowQuery;
    s32 abilityRestrictionActive;
    s32 availableCostResource;
    s32 abilityRowIndex;
    s32 choiceCount;
    s32 buildMode;
    s32 usesAlternateCostResource;
    u8 *disabledChoiceBitsBase;
    buildMode = mode;
    abilityRows = choiceHost->rows.abilityRows;
    abilityRestrictionActive = Unit_TestFlagSafe(choiceHost->unit, 0x1c);
    choiceCount = 0;
    availableCostResource = choiceHost->secondaryResourceBudget;
    listConfiguration->listLayoutMode = choiceCount;
    usesAlternateCostResource = choiceCount;
    MI_CpuFill8(&rowQuery, 0, 4);
    rowQuery.f24 = 1;
    rowQuery.f25 = 0;
    rowQuery.b1 = 3;
    switch (buildMode) {
    case 1:
        rowQuery.loadoutFilterMode = 1;
        choiceHost->rowCount = Unit_BuildFilteredLoadoutAbilityRows(0x40, abilityRows, choiceHost->unit, &rowQuery);
        listConfiguration->listLayoutMode = 2;
        listConfiguration->extraText = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
        break;
    case 0:
        rowQuery.abilityGroupId = choiceHost->choiceArgument;
        choiceHost->rowCount = Unit_BuildAbilityRows(0x40, abilityRows, choiceHost->unit, &rowQuery);
        listConfiguration->listLayoutMode = 2;
        listConfiguration->extraText = Msg_GetString((u16)(choiceHost->choiceArgument + 0x7d0), 0, 0);
        break;
    case 2:
        rowQuery.loadoutFilterMode = 0;
        choiceHost->rowCount = Unit_BuildFilteredLoadoutAbilityRows(0x40, abilityRows, choiceHost->unit, &rowQuery);
        listConfiguration->listLayoutMode = 2;
        listConfiguration->extraText = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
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
        disabledChoiceBitsBase = choiceHost->disabledChoiceBits;
        abilityRow = &choiceHost->rows.abilityRows[abilityRowIndex];
        rowData->primaryTexts[choiceCount] = Msg_GetString((u16)(abilityRow->abilityId + 0x3b8 + 0x800), 0, 0);
        rowData->rowItemIds[choiceCount] = abilityRowIndex + 10;
        if (abilityRow->showCostOrItemCount) {
            listConfiguration->textRowLayout.secondaryTextAlignmentMode = 2;
            listConfiguration->textRowLayout.columnGapPixels = 8;
            listConfiguration->textRowLayout.rightPaddingPixels = 0;
            {
                u32 costOrItemCount = abilityRow->costOrItemCount;
                rowData->formatSecondaryValues = 1;
                rowData->secondaryTextsOrValues[choiceCount] = costOrItemCount;
                if (costOrItemCount == 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
            }
        }
        if (usesAlternateCostResource) {
            if (abilityRow->disabled || (abilityRow->hasBaseCost && availableCostResource <= abilityRow->costOrItemCount)) BattleMenu_DisableEntry(choiceHost, choiceCount);
        } else {
            if (abilityRow->disabled || (abilityRow->hasBaseCost && availableCostResource < abilityRow->costOrItemCount)) BattleMenu_DisableEntry(choiceHost, choiceCount);
        }
        if (!abilityRow->abilityFlag09 && abilityRestrictionActive != 0) BattleMenu_DisableEntry(choiceHost, choiceCount);
        if (abilityRow->checksBattleSlotAbilityMask) {
            /* mwcc emits ARM register LSL using the low8 count bits, zero for32..255. */
            if (BattleSlot_GetProperty(choiceHost->battleSlot, 0x38) & (1 << ((u16)abilityRow->abilityId - 0x289))) BattleMenu_DisableEntry(choiceHost, choiceCount);
        }
        if (SaveData_GetFlag(0x33) != 0 && abilityRow->abilityId != 0x3f) BitArray_Set(disabledChoiceBitsBase, choiceCount, 1);
        choiceCount++;
        abilityRowIndex++;
    }
cond:
    if (abilityRowIndex < choiceHost->rowCount) goto body;
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->visibleRowCount = choiceCount > 5 ? 5 : choiceCount;
    return choiceCount;
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset

s32 BattleMenu_BuildSelectedGroupAbilityChoices(void *host, void *configuration, u8 *choiceListData)
{
    return BattleMenu_BuildAbilityChoicesByMode((BattleMenuChoiceHost *)host, (ObjListWindowCreateInfo *)configuration, (ObjListWindowRowData *)choiceListData, 0);
}

#pragma opt_strength_reduction off
s32 BattleMenu_BuildItemCategoryChoices(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    ObjListWindowCreateInfo *listConfiguration = (ObjListWindowCreateInfo *)configuration;
    ObjListWindowRowData *rowData = (ObjListWindowRowData *)choiceListData;
    s32 categoryIndex;
    s32 choiceIndex;
    choiceIndex = 0;
    categoryIndex = choiceIndex;
    goto cond;
body:
    {
        rowData->primaryTexts[choiceIndex] = Msg_GetString((u16)(categoryIndex + 0x93 + 0x2300), 0, 0);
        rowData->rowItemIds[choiceIndex] = categoryIndex + 0xa;
        choiceHost->rowCount = Unit_BuildAvailableItemList((void *)(choiceHost->unit), 0x80, (u16 *)(0), (void *)((categoryIndex + 0x81) & 0xff));
        if (choiceHost->rowCount == 0) BattleMenu_DisableEntry(choiceHost, choiceIndex);
        choiceIndex++;
        categoryIndex++;
    }
cond:
    if (categoryIndex < 6) goto body;
    listConfiguration->listLayoutMode = 2;
    listConfiguration->extraText = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->visibleRowCount = choiceIndex > 5 ? 5 : choiceIndex;
    return choiceIndex;
}
#pragma opt_strength_reduction reset

#pragma opt_common_subs off
#pragma opt_strength_reduction off
extern u32 Unit_GetAvailableItemCount(u32 unit, s32 itemId);
s32 BattleMenu_BuildAvailableItemChoices(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    ObjListWindowCreateInfo *listConfiguration = (ObjListWindowCreateInfo *)configuration;
    ObjListWindowRowData *rowData = (ObjListWindowRowData *)choiceListData;
    s32 availableItemIndex;
    s32 choiceIndex;
    u32 availableItemQuantity;
    listConfiguration->textRowLayout.secondaryTextAlignmentMode = 2;
    listConfiguration->textRowLayout.columnGapPixels = 8;
    choiceIndex = 0;
    listConfiguration->textRowLayout.rightPaddingPixels = 0;
    choiceHost->rowCount = Unit_BuildAvailableItemList((void *)(choiceHost->unit), 0x80, choiceHost->rows.itemIds, (void *)((choiceHost->choiceArgument + 0x81) & 0xff));
    availableItemIndex = choiceIndex;
    goto cond;
body:
    {
        rowData->primaryTexts[choiceIndex] = Msg_GetString((u16)(choiceHost->rows.itemIds[availableItemIndex] + 0x2f8 + 0x2800), 0, 0);
        rowData->rowItemIds[choiceIndex] = availableItemIndex + 0xa;
        availableItemQuantity = Unit_GetAvailableItemCount(choiceHost->unit, choiceHost->rows.itemIds[availableItemIndex]);
        rowData->formatSecondaryValues = 1;
        rowData->secondaryTextsOrValues[choiceIndex] = availableItemQuantity;
        choiceIndex++;
        availableItemIndex++;
    }
cond:
    if (availableItemIndex < choiceHost->rowCount) goto body;
    listConfiguration->listLayoutMode = 2;
    listConfiguration->extraText = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->visibleRowCount = choiceIndex > 5 ? 5 : choiceIndex;
    return choiceIndex;
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset

s32 BattleMenu_BuildFilteredLoadoutAbilityChoices(void *host, void *configuration, u8 *choiceListData)
{
    return BattleMenu_BuildAbilityChoicesByMode((BattleMenuChoiceHost *)host, (ObjListWindowCreateInfo *)configuration, (ObjListWindowRowData *)choiceListData, 1);
}

s32 BattleMenu_BuildUniqueFilteredLoadoutAbilityChoices(void *host, void *configuration, u8 *choiceListData)
{
    return BattleMenu_BuildAbilityChoicesByMode((BattleMenuChoiceHost *)host, (ObjListWindowCreateInfo *)configuration, (ObjListWindowRowData *)choiceListData, 1);
}

extern s32 Battle_CountUnitsByDataGroup(u32 unitDataGroupId, s32 applyAdditionalFlagFilter);
#pragma opt_strength_reduction off
s32 BattleMenu_BuildUnitDataGroupChoices(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    ObjListWindowCreateInfo *listConfiguration = (ObjListWindowCreateInfo *)configuration;
    ObjListWindowRowData *rowData = (ObjListWindowRowData *)choiceListData;
    s32 unitDataGroupId;
    s32 choiceIndex;
    choiceIndex = 0;
    unitDataGroupId = 1;
    goto cond;
body:
    {
        rowData->primaryTexts[choiceIndex] = Msg_GetString((u16)(choiceIndex + 0x384 + 0x2000), 0, 0);
        rowData->rowItemIds[choiceIndex] = unitDataGroupId + 0xa;
        if (Battle_CountUnitsByDataGroup(unitDataGroupId & 0xff, 0) == 0) BattleMenu_DisableEntry(choiceHost, choiceIndex);
        choiceIndex++;
        unitDataGroupId++;
    }
cond:
    if (unitDataGroupId <= 7) goto body;
    listConfiguration->listLayoutMode = 2;
    listConfiguration->extraText = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->visibleRowCount = choiceIndex > 5 ? 5 : choiceIndex;
    return choiceIndex;
}
#pragma opt_strength_reduction reset

extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 UiTextPanel_GetMinimumGroupY(s32 horizontalGroupIndex);
extern void UiWindow_GetOrCreateNumericWindow(s32 displayType, void *configuration);
static inline s32 BattleMenu_HasPowerOfTenProperty(u32 unit, s32 propertyMask)
{
    return (Unit_GetProperty(unit, 8) & propertyMask) != 0;
}
#pragma opt_strength_reduction off
s32 BattleMenu_BuildPowerOfTenValueChoices(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    ObjListWindowCreateInfo *listConfiguration = (ObjListWindowCreateInfo *)configuration;
    ObjListWindowRowData *rowData = (ObjListWindowRowData *)choiceListData;
    struct {
        u32 valueSourceMode;
        u32 localValue;
        u32 placementMode;
        u16 xPlacementOperand;
        u16 yPlacementOperand;
    } numericWindowConfiguration;
    s32 valueChoiceIndex;
    s32 choiceIndex;
    u32 powerOfTenValue;
    u32 unitGrowthStage;
    powerOfTenValue = 10;
    choiceIndex = 0;
    unitGrowthStage = Unit_GetProperty(choiceHost->unit, 0xe) & 0xff;
    valueChoiceIndex = choiceIndex;
    goto cond;
body:
    {
        u32 unit;
        s32 useUnitPropertyThresholds;
        rowData->primaryTexts[choiceIndex] = Msg_GetString((u16)(valueChoiceIndex + 0x38c + 0x2000), 0, 0);
        rowData->rowItemIds[choiceIndex] = valueChoiceIndex + 0xa;
        unit = choiceHost->unit;
        useUnitPropertyThresholds = 1;
        if (!BattleMenu_HasPowerOfTenProperty(unit, 1)) {
            if (!BattleMenu_HasPowerOfTenProperty(unit, 4)) useUnitPropertyThresholds = 0;
        }
        if (useUnitPropertyThresholds) {
            if (valueChoiceIndex == 1 && unitGrowthStage < 0xb) {
                BattleMenu_DisableEntry(choiceHost, choiceIndex);
            } else if (valueChoiceIndex == 2 && unitGrowthStage < 0x15) {
                BattleMenu_DisableEntry(choiceHost, choiceIndex);
            } else if (valueChoiceIndex == 3 && unitGrowthStage < 0x28) {
                BattleMenu_DisableEntry(choiceHost, choiceIndex);
            }
        } else {
            if (powerOfTenValue > SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil) BattleMenu_DisableEntry(choiceHost, choiceIndex);
        }
        *(u32 *)((u8 *)choiceHost->rows.values + choiceIndex * 4) = powerOfTenValue;
        powerOfTenValue = powerOfTenValue * 10;
        choiceIndex++;
        valueChoiceIndex++;
    }
cond:
    if (valueChoiceIndex < 4) goto body;
    listConfiguration->listLayoutMode = 2;
    listConfiguration->extraText = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->visibleRowCount = choiceIndex > 5 ? 5 : choiceIndex;
    MI_CpuFill8(&numericWindowConfiguration, 0, 0x10);
    numericWindowConfiguration.placementMode = 2;
    numericWindowConfiguration.xPlacementOperand = 0xfff;
    numericWindowConfiguration.yPlacementOperand = UiTextPanel_GetMinimumGroupY(0) + 8;
    UiWindow_GetOrCreateNumericWindow(0, &numericWindowConfiguration);
    listConfiguration->yOffsetPixels = listConfiguration->yOffsetPixels - 0x10;
    return choiceIndex;
}
#pragma opt_strength_reduction reset

s32 BattleMenu_BuildGroup87AbilityChoices(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    ObjListWindowCreateInfo *listConfiguration = (ObjListWindowCreateInfo *)configuration;
    s32 choiceCount;
    choiceHost->choiceArgument = 0x57;
    choiceCount = BattleMenu_BuildAbilityChoicesByMode(choiceHost, listConfiguration, (ObjListWindowRowData *)choiceListData, 0);
    listConfiguration->listLayoutMode = 2;
    listConfiguration->extraText = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
    return choiceCount;
}

extern u32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, u8 *out, s32 max);
extern s32 Unit_IsTileTraversable(u32 unit, s32 b, s32 c);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
static inline s32 BattleMenu_HasFilteredUnitProperty(u32 unit, s32 propertyMask)
{
    return (Unit_GetProperty(unit, 8) & propertyMask) != 0;
}
#pragma opt_strength_reduction off
s32 BattleMenu_BuildFilteredUnitChoices(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    ObjListWindowCreateInfo *listConfiguration = (ObjListWindowCreateInfo *)configuration;
    ObjListWindowRowData *rowData = (ObjListWindowRowData *)choiceListData;
    s32 filteredUnitIndex;
    s32 choiceIndex;
    choiceHost->copySelectedUnitToChoiceResult = 1;
    choiceIndex = 0;
    choiceHost->rowCount = UnitList_CollectUnits(2, choiceIndex, (u8 *)choiceHost->rows.units, 0xc);
    filteredUnitIndex = choiceIndex;
    goto cond;
body:
    {
        u32 unit;
        s32 disableChoiceForUnitProperties;
        rowData->primaryTexts[choiceIndex] = Msg_GetString((u16)Unit_GetProperty(choiceHost->rows.units[filteredUnitIndex], 9), 0, 0);
        rowData->rowItemIds[choiceIndex] = choiceIndex + 0xa;
        unit = choiceHost->unit;
        disableChoiceForUnitProperties = 1;
        if (!BattleMenu_HasFilteredUnitProperty(unit, 1)) {
            if (!BattleMenu_HasFilteredUnitProperty(unit, 4)) disableChoiceForUnitProperties = 0;
        }
        if (disableChoiceForUnitProperties) BitArray_Set(choiceHost->disabledChoiceBits, choiceIndex, 1);
        if (Unit_IsTileTraversable(*(u32 *)((u8 *)choiceHost->rows.units + choiceIndex * 4), (s8)(u8)choiceHost->targetTileX, (s8)(u8)choiceHost->targetTileY) == 0) {
            BitArray_Set(choiceHost->disabledChoiceBits, choiceIndex, 1);
        } else if (SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded != 0) {
            BattleMenu_DisableEntry(choiceHost, choiceIndex);
        }
        choiceIndex++;
        filteredUnitIndex++;
    }
cond:
    if (filteredUnitIndex < choiceHost->rowCount) goto body;
    listConfiguration->listLayoutMode = 2;
    listConfiguration->extraText = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.rootAbilityId + 0x3b8 + 0x800), 0, 0);
    listConfiguration->primaryTitleSelector = 0;
    listConfiguration->visibleRowCount = choiceIndex > 5 ? 5 : choiceIndex;
    return choiceIndex;
}
#pragma opt_strength_reduction reset

s32 BattleMenu_BuildAlternateUnitAbilityChoices(void *host, void *configuration, u8 *choiceListData)
{
    BattleMenuChoiceHost *choiceHost = (BattleMenuChoiceHost *)host;
    u32 originalUnit = choiceHost->unit;
    choiceHost->unit = choiceHost->choiceArgument;
    choiceHost->secondaryResourceBudget = Unit_GetProperty(choiceHost->unit, 0x1f);
    choiceHost->primaryResourceBudget = Unit_GetProperty(choiceHost->unit, 0x1d);
    BattleMenu_BuildAbilityChoicesByMode(choiceHost, (ObjListWindowCreateInfo *)configuration, (ObjListWindowRowData *)choiceListData, 2);
    choiceHost->unit = originalUnit;
}

extern s32 UiTextPanel_GetStateById(s32 panelId);
extern void UiTextPanel_Show(s32 horizontalGroupIndex, s32 panelId, s32 messageId, s32 verticalSlotIndex);
extern void UiTextPanel_SetNormalBrightnessById(s32 panelId, s32 normalBrightnessEnabled);
extern s32 Obj_CreateListWindow(ObjListWindowCreateInfo *listConfiguration, ObjListWindowRowData *choiceListData);
extern void Obj_DisableChoiceById(u32 objectId, s32 choiceIndex);
extern void Obj_SetCancelKeyMaskById(u32 objectId, s32 cancelKeyMask);
extern void Obj_SetCurrentById(u32 objectId);
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 BattleMenu_CreateCurrentChoiceList(BattleMenuChoiceHost *choiceHostBytes, s32 flag)
{
    s32 initialChoiceIndex;
    s32 choiceTypeIndex;
    ObjListWindowRowData *choiceListData;
    BattleMenuChoiceHost *choiceHost;
    s32 r6;
    ObjListWindowCreateInfo listConfiguration;
    s32 rememberedDisplayRow;
    s32 i;
    s32 additionalPanelState;
    s32 choiceCount;
    s32 panelState;
    r6 = 0xb0;
    choiceHost = choiceHostBytes;
    choiceListData = &choiceHost->rowData;
    MI_CpuFill8(&listConfiguration, 0, sizeof(ObjListWindowCreateInfo));
    listConfiguration.primaryTitleSelector = 0;
    listConfiguration.secondaryTitleSelector = 0;
    MI_CpuFill8(choiceListData, 0, sizeof(ObjListWindowRowData));
    choiceListData->flagsByte |= 2;
    choiceListData->textAllocationHeapId = 5;
    listConfiguration.widthMode = 1;
    listConfiguration.transitionMode = 1;
    listConfiguration.placementCornerMode = 3;
    panelState = UiTextPanel_GetStateById(0x10);
    if (panelState == 0 || panelState >= 5) {
        UiTextPanel_Show(0, 0x10, 0x233b, 0);
    }
    if (choiceHost->choiceTypeIndex == 0) {
        additionalPanelState = UiTextPanel_GetStateById(0x20);
        if (additionalPanelState == 0 || additionalPanelState >= 5) {
            UiTextPanel_Show(0, 0x20, 0x23a4, 1);
            UiTextPanel_SetNormalBrightnessById(0x20, (choiceHost->choiceControlFlags & 1) != 0);
            r6 = 0xa0;
        }
    }
    listConfiguration.xOffsetPixels = 0;
    listConfiguration.yOffsetPixels = r6 - 0xc4;
    choiceCount = gBattleMenuChoiceBuilders[choiceHost->choiceTypeIndex](choiceHost, &listConfiguration, (u8 *)choiceListData);
    if (flag == 0) listConfiguration.openSoundSuppressed = 1;
    listConfiguration.flagsWord |= 0xe;
    choiceHost->choiceCount = choiceCount;
    initialChoiceIndex = 0;
    rememberedDisplayRow = 0;
    choiceListData->rowCount = choiceCount;
    i = 0;
    goto c1;
b1:
    {
        r6 = choiceHost->choiceTypeIndex;
        if (choiceListData->rowItemIds[i] == gBattleMenuFirstRememberedChoiceValue[r6].choiceValue) {
            initialChoiceIndex = i & 0xff;
            rememberedDisplayRow = gBattleMenuFirstRememberedChoiceDisplayRow[r6].displayRow;
            goto d1;
        }
        i++;
    }
c1:
    if (i < choiceCount) goto b1;
d1:
    listConfiguration.initialChoice = initialChoiceIndex;
    i = 0x48;
    listConfiguration.preferredSelectionRow = rememberedDisplayRow;
    listConfiguration.minimumWidthPixels = i;
    choiceHost->choiceWindowId = Obj_CreateListWindow(&listConfiguration, choiceListData);
    i = 0;
    goto c2;
b2:
    if (BitArray_Test(choiceHost->disabledChoiceBits, i) != 0) Obj_DisableChoiceById(choiceHost->choiceWindowId, i & 0xff);
    i++;
c2:
    if (i < choiceCount) goto b2;
    choiceTypeIndex = choiceHost->choiceTypeIndex;
    if (choiceTypeIndex != 0xc && choiceTypeIndex != 0xb && choiceTypeIndex != 6) goto other;
    Obj_SetCancelKeyMaskById(choiceHost->choiceWindowId, 2);
    goto fin;
other:
    Obj_SetCancelKeyMaskById(choiceHost->choiceWindowId, 0x102);
fin:
    Obj_SetCurrentById(choiceHost->choiceWindowId);
    return 1;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

s32 BattleMenu_MapAbilityKindToChoiceType(s32 abilityKind)
{
    switch (abilityKind) {
    case 6: return 3;
    case 9: return 5;
    case 2: return 7;
    case 3: return 8;
    case 7: return 9;
    case 8: return 10;
    default: return -1;
    }
}

#pragma opt_propagation off

extern s32 Obj_GetSelectedItemById(u32 objectId);
extern void Obj_ClearCurrentById(u32 objectId);
extern void UiTextPanel_HideById(s32 panelId);
extern void HelpWindow_RequestClose(void);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void MsgGroup_Unload(s32 messageGroupId);

void BattleMenu_ProcessChoiceConfirmation(BattleMenuChoiceHost *choiceHost)
{
    s32 selectedChoiceValue = Obj_GetSelectedItemById(choiceHost->choiceWindowId);
    BattleMenuChoiceConfiguration *nextChoiceConfiguration = &choiceHost->nextChoiceConfiguration;
    switch (choiceHost->choiceTypeIndex) {
    case 0:
        if (selectedChoiceValue == 3) {
            choiceHost->publishChoiceResultOnClose = 0;
            choiceHost->recreateHostOnDestroy = 1;
            nextChoiceConfiguration->words[4] = 0;
            nextChoiceConfiguration->choiceTypeIndex = 1;
            nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
            nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
            nextChoiceConfiguration->choiceArgument = 0;
            UiTextPanel_HideById(0x20);
        } else {
            choiceHost->publishChoiceResultOnClose = 1;
            choiceHost->choiceResult.resultArgument = 0;
            switch (selectedChoiceValue) {
            case 4:
                choiceHost->choiceResult.resultCode = 0x10000004;
                break;
            case 2:
                choiceHost->choiceResult.resultCode = 0x10000003;
                break;
            case 1:
                choiceHost->choiceResult.resultCode = choiceHost->tilePrefixChoiceMode ? 0x10000006 : 0x10000005;
                choiceHost->choiceResult.resultArgument = choiceHost->tileChoiceCode;
                break;
            }
            MsgGroup_Unload(0x2f);
            MsgGroup_Unload(0x1e);
            MsgGroup_Unload(0x1f);
            UiTextPanel_HideById(0x10);
            UiTextPanel_HideById(0x20);
            HelpWindow_RequestClose();
        }
        break;
    case 1:
        if (selectedChoiceValue == 5) {
            choiceHost->publishChoiceResultOnClose = 1;
            choiceHost->choiceResult.resultCode = 0x31f;
            choiceHost->choiceResult.resultArgument = 0;
            UiTextPanel_HideById(0x10);
            UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
            HelpWindow_RequestClose();
        } else {
            choiceHost->publishChoiceResultOnClose = 0;
            choiceHost->recreateHostOnDestroy = 1;
            nextChoiceConfiguration->words[4] = 0;
            nextChoiceConfiguration->choiceTypeIndex = 2;
            nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
            nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
            nextChoiceConfiguration->choiceArgument = 0;
            switch (selectedChoiceValue) {
            case 6: nextChoiceConfiguration->choiceArgument = Unit_GetProperty(choiceHost->unit, 10); break;
            case 7: nextChoiceConfiguration->choiceArgument = Unit_GetProperty(choiceHost->unit, 11); break;
            case 8: nextChoiceConfiguration->choiceArgument = 0x56; break;
            case 9: nextChoiceConfiguration->choiceArgument = 0x58; break;
            }
        }
        break;
    case 2:
    case 5:
    case 6:
    case 10: {
        BattleMenuAbilityChoiceRow *selectedAbilityRow = &choiceHost->rows.abilityRows[selectedChoiceValue - 10];
        AbilityDataRecord *abilityRecord = AbilityData_GetRecord(selectedAbilityRow->abilityId);
        s32 mappedChoiceTypeIndex = BattleMenu_MapAbilityKindToChoiceType(abilityRecord->unk_0f);
        if (mappedChoiceTypeIndex >= 0) {
            choiceHost->publishChoiceResultOnClose = 0;
            choiceHost->recreateHostOnDestroy = 1;
            nextChoiceConfiguration->words[4] = 0;
            nextChoiceConfiguration->choiceTypeIndex = mappedChoiceTypeIndex;
            nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
            nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
            nextChoiceConfiguration->choiceArgument = 0;
        } else {
            choiceHost->publishChoiceResultOnClose = 1;
            choiceHost->choiceResult.resultCode = selectedAbilityRow->abilityId;
            choiceHost->choiceResult.resultArgument = selectedAbilityRow->abilityEntryIndex;
            choiceHost->choiceResult.choiceCode = abilityRecord->unk_0f;
            if (choiceHost->choiceTypeIndex != 5 && choiceHost->choiceTypeIndex != 6) {
            } else {
                choiceHost->choiceResult.choiceCode = 9;
            }
            UiTextPanel_HideById(0x10);
            UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
            HelpWindow_RequestClose();
        }
        if (choiceHost->choiceTypeIndex != 6) {
            gBattleMenuRetainedChoiceState.abilityId = selectedAbilityRow->abilityId;
            gBattleMenuRetainedChoiceState.abilityEntryIndex = selectedAbilityRow->abilityEntryIndex;
        }
        if (choiceHost->choiceTypeIndex == 2) {
            gBattleMenuRetainedChoiceState.rootAbilityId = selectedAbilityRow->abilityId;
        }
        break;
    }
    case 3:
        choiceHost->publishChoiceResultOnClose = 0;
        choiceHost->recreateHostOnDestroy = 1;
        nextChoiceConfiguration->words[4] = 0;
        nextChoiceConfiguration->choiceTypeIndex = 4;
        nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
        nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
        nextChoiceConfiguration->choiceArgument = selectedChoiceValue - 10;
        break;
    case 4:
        choiceHost->publishChoiceResultOnClose = 1;
        choiceHost->choiceResult.resultCode = gBattleMenuRetainedChoiceState.abilityId;
        choiceHost->choiceResult.resultArgument = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        *(u16 *)&choiceHost->choiceResult.selectionValue = choiceHost->rows.itemIds[selectedChoiceValue - 10];
        choiceHost->choiceResult.choiceCode = 6;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    case 8:
        choiceHost->publishChoiceResultOnClose = 1;
        choiceHost->choiceResult.resultCode = gBattleMenuRetainedChoiceState.abilityId;
        choiceHost->choiceResult.resultArgument = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        *(u8 *)&choiceHost->choiceResult.selectionValue = selectedChoiceValue - 10;
        choiceHost->choiceResult.choiceCode = 3;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    case 9:
        choiceHost->publishChoiceResultOnClose = 1;
        choiceHost->choiceResult.resultCode = gBattleMenuRetainedChoiceState.abilityId;
        choiceHost->choiceResult.resultArgument = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        choiceHost->choiceResult.selectionValue = choiceHost->rows.values[selectedChoiceValue - 10];
        choiceHost->choiceResult.choiceCode = 7;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        UiWindow_RequestDefaultNumericWindowClose();
        HelpWindow_RequestClose();
        break;
    case 7: {
        BattleMenuAbilityChoiceRow *uniqueAbilityRow = &choiceHost->rows.abilityRows[selectedChoiceValue - 10];
        choiceHost->publishChoiceResultOnClose = 1;
        choiceHost->choiceResult.resultCode = uniqueAbilityRow->abilityId;
        choiceHost->choiceResult.resultArgument = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        choiceHost->choiceResult.choiceCode = 2;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    case 11: {
        u32 selectedUnit = choiceHost->rows.units[selectedChoiceValue - 10];
        choiceHost->publishChoiceResultOnClose = 1;
        choiceHost->choiceResult.resultCode = gBattleMenuRetainedChoiceState.abilityId;
        choiceHost->choiceResult.resultArgument = gBattleMenuRetainedChoiceState.abilityEntryIndex;
        choiceHost->choiceResult.selectionValue = selectedUnit;
        choiceHost->choiceResult.choiceCode = 1;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    case 12: {
        BattleMenuAbilityChoiceRow *alternateUnitAbilityRow = &choiceHost->rows.abilityRows[selectedChoiceValue - 10];
        choiceHost->publishChoiceResultOnClose = 1;
        choiceHost->choiceResult.resultCode = alternateUnitAbilityRow->abilityId;
        choiceHost->choiceResult.resultArgument = alternateUnitAbilityRow->abilityEntryIndex;
        choiceHost->choiceResult.selectionValue = choiceHost->choiceArgument;
        choiceHost->choiceResult.choiceCode = 10;
        UiTextPanel_HideById(0x10);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        break;
    }
    }
    Obj_ClearCurrentById(choiceHost->choiceWindowId);
}
#pragma opt_propagation reset

extern u32 Obj_GetLastChoiceKeyMaskById(u32 windowId);
extern void Sound_PlayMenuEffect(s32 soundId);
extern void UiWindow_AdvanceCurrentTextRequest(void);

s32 BattleMenu_ProcessChoiceCancelRequest(BattleMenuChoiceHost *choiceHost)
{
    u32 alternateCancelRequested = 0;
    BattleMenuChoiceConfiguration *nextChoiceConfiguration = &choiceHost->nextChoiceConfiguration;
    if (Obj_GetLastChoiceKeyMaskById(choiceHost->choiceWindowId) & 0x100) {
        alternateCancelRequested = 1;
        goto L1c8;
    }
    switch (choiceHost->choiceTypeIndex) {
    case 0:
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
    case 6:
    case 11:
    case 12:
    L1c8:
        if ((choiceHost->choiceControlFlags & 4) == 0) {
            Sound_PlayMenuEffect(10);
            return 0;
        }
        if (alternateCancelRequested != 0) {
            MsgGroup_Unload(0x2f);
            MsgGroup_Unload(0x1e);
            MsgGroup_Unload(0x1f);
            gBattleMenuCurrentTextRequestEnabled = 0;
        }
        Obj_ClearCurrentById(choiceHost->choiceWindowId);
        choiceHost->publishChoiceResultOnClose = 1;
        choiceHost->choiceResult.resultArgument = 0;
        choiceHost->choiceResult.resultCode = (Obj_GetLastChoiceKeyMaskById(choiceHost->choiceWindowId) & 0x100) ? 0x10000002 : 0x10000001;
        UiWindow_RequestDefaultNumericWindowClose();
        UiTextPanel_HideById(0x10);
        UiTextPanel_HideById(0x20);
        UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
        HelpWindow_RequestClose();
        return 1;
    case 1:
    case 2:
    case 4:
        nextChoiceConfiguration->words[4] = alternateCancelRequested;
        nextChoiceConfiguration->choiceTypeIndex = choiceHost->choiceTypeIndex - 1;
        nextChoiceConfiguration->choiceArgument = alternateCancelRequested;
        if (choiceHost->choiceTypeIndex == 1) {
            UiWindow_AdvanceCurrentTextRequest();
        }
        break;
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
        nextChoiceConfiguration->words[4] = alternateCancelRequested;
        nextChoiceConfiguration->choiceTypeIndex = 2;
        nextChoiceConfiguration->choiceArgument = alternateCancelRequested;
        switch (gBattleMenuFirstRememberedChoiceValue[1].choiceValue) {
        case 6: nextChoiceConfiguration->choiceArgument = Unit_GetProperty(choiceHost->unit, 10); break;
        case 7: nextChoiceConfiguration->choiceArgument = Unit_GetProperty(choiceHost->unit, 11); break;
        case 8: nextChoiceConfiguration->choiceArgument = 0x56; break;
        case 9: nextChoiceConfiguration->choiceArgument = 0x58; break;
        }
        UiWindow_RequestDefaultNumericWindowClose();
        break;
    }
    choiceHost->publishChoiceResultOnClose = 0;
    choiceHost->recreateHostOnDestroy = 1;
    nextChoiceConfiguration->battleSlot = choiceHost->battleSlot;
    nextChoiceConfiguration->choiceControlFlags = choiceHost->choiceControlFlags;
    Obj_ClearCurrentById(choiceHost->choiceWindowId);
    return 1;
}

s32 BattleMenu_ProcessRootChoiceExit(BattleMenuChoiceHost *choiceHost)
{
    switch (choiceHost->choiceTypeIndex) {
    case 0:
        Obj_ClearCurrentById(choiceHost->choiceWindowId);
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
        choiceHost->publishChoiceResultOnClose = 1;
        choiceHost->choiceResult.resultArgument = 0;
        choiceHost->choiceResult.resultCode = 0x10000007;
        Sound_PlayMenuEffect(1);
        UiTextPanel_HideById(0x10);
        UiTextPanel_HideById(0x20);
        HelpWindow_RequestClose();
        return 1;
    default:
        return 0;
    }
}

u16 BattleMenu_GetSelectedChoiceHelpMessageId(BattleMenuChoiceHost *choiceHost)
{
    s32 selectedChoiceValue = Obj_GetSelectedItemById(choiceHost->choiceWindowId);
    switch (choiceHost->choiceTypeIndex) {
    case 0:
        switch (selectedChoiceValue) {
        case 4: return 0x908b;
        case 3: return 0x908a;
        case 2: return 0x9089;
        case 1: {
            u32 tileChoiceCode;
            if (choiceHost->tilePrefixChoiceMode != 0 || (tileChoiceCode = choiceHost->tileChoiceCode) == 12 || tileChoiceCode == 15) {
                return 0x90e0;
            }
            if (tileChoiceCode == 14) return 0x90de;
            if (tileChoiceCode == 13) return 0x90df;
            return tileChoiceCode + 0x90d3;
        }
        }
        break;
    case 1:
        switch (selectedChoiceValue) {
        case 5: return 0x7c37;
        case 6: return Unit_GetProperty(choiceHost->unit, 10) + 0x7530;
        case 7: return Unit_GetProperty(choiceHost->unit, 11) + 0x7530;
        case 8: return 0x7586;
        case 9: return 0x908c;
        }
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 10:
    case 12:
        return choiceHost->rows.abilityRows[selectedChoiceValue - 10].abilityId + 0x7918;
    case 3:
    case 4:
    case 8:
    case 9:
    case 11:
        return gBattleMenuRetainedChoiceState.abilityId + 0x7918;
    }
    return 0xffff;
}

typedef struct {
    u16 messageId;
    u8 b;
    s8 c;
    u8 useMessageId : 1;
    u8 g : 7;
    u8 pad;
} BattleMenuHelpWindowHostView;

extern s32 HelpWindow_IsClosed(void);
extern s32 HelpWindow_IsReady(void);
extern void HelpWindow_SetMessageWindowFlagNine(s32 messageWindowFlagNine);
extern void HelpWindow_CreateFromRequest(void *request);
extern void HelpWindow_UpdateFromRequest(void *request);

s32 BattleMenu_ToggleOrUpdateHelpWindow(BattleMenuChoiceHost *choiceHost, s32 selectionChanged)
{
    BattleMenuHelpWindowHostView helpRequest;
    u16 helpMessageId;
    if (UiTextPanel_GetStateById(0x10) != 4) {
        return 0;
    }
    if (HelpWindow_IsClosed() != 0) {
        if (selectionChanged == 0) {
            helpMessageId = BattleMenu_GetSelectedChoiceHelpMessageId(choiceHost);
            if (helpMessageId == 0xffff) {
                UiTextPanel_SetNormalBrightnessById(0x10, 0);
                UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
                Sound_PlayMenuEffect(10);
            } else {
                UiWindow_SetCurrentTextRequestEnabled(0);
                UiTextPanel_SetNormalBrightnessById(0x10, 1);
                MI_CpuFill8(&helpRequest, 0, 6);
                helpRequest.messageId = helpMessageId;
                helpRequest.useMessageId = 1;
                helpRequest.c = -16;
                HelpWindow_SetMessageWindowFlagNine(1);
                HelpWindow_CreateFromRequest(&helpRequest);
                choiceHost->cachedHelpMessageId = helpMessageId;
                return 3;
            }
        }
    } else if (HelpWindow_IsReady() != 0) {
        if (selectionChanged == 0) {
            UiWindow_SetCurrentTextRequestEnabled(gBattleMenuCurrentTextRequestEnabled);
            HelpWindow_RequestClose();
            return 6;
        }
        helpMessageId = BattleMenu_GetSelectedChoiceHelpMessageId(choiceHost);
        if (choiceHost->cachedHelpMessageId != helpMessageId && helpMessageId != 0xffff) {
            MI_CpuFill8(&helpRequest, 0, 6);
            helpRequest.b = 0xff;
            helpRequest.messageId = helpMessageId;
            helpRequest.useMessageId = 1;
            helpRequest.c = -16;
            HelpWindow_UpdateFromRequest(&helpRequest);
            choiceHost->cachedHelpMessageId = helpMessageId;
            UiTextPanel_SetNormalBrightnessById(0x10, 1);
            return 3;
        }
    }
    return 0;
}

extern void Text_SetPrimaryArgument(u32 primaryArgument);

void BattleMenu_UpdateSelectedChoiceText(BattleMenuChoiceHost *choiceHost)
{
    s32 selectedChoiceValue = Obj_GetSelectedItemById(choiceHost->choiceWindowId);
    if (choiceHost->copySelectedUnitToChoiceResult != 0) {
        gBattleMenuChoiceResult.selectionValue = choiceHost->rows.units[selectedChoiceValue - 10];
    }
    switch (choiceHost->choiceTypeIndex) {
    case 1:
        if (selectedChoiceValue == 5) {
            BattleMenu_SetHelpTextRequest(choiceHost, 0, 0x31f);
        } else {
            BattleMenu_SetHelpTextRequest(choiceHost, 0, 0);
        }
        break;
    case 2:
    case 10:
        BattleMenu_SetHelpTextRequest(choiceHost, 0, choiceHost->rows.abilityRows[selectedChoiceValue - 10].abilityId);
        break;
    case 5:
        BattleMenu_SetHelpTextRequest(choiceHost, 1, 0xb883);
        break;
    case 6:
        Text_SetPrimaryArgument(gBattleMenuRetainedChoiceState.abilityId);
        BattleMenu_SetHelpTextRequest(choiceHost, 1, 0xb88d);
        break;
    }
}

extern void UiObj_SendReadyMessage(BattleMenuChoiceHost *receiver, s32 argument0, s32 argument1);
extern void UiObj_SetRect(BattleMenuChoiceHost *object, s32 x, s32 y, s32 width, s32 height);
extern void UiObj_ShowTree(BattleMenuChoiceHost *treeCursor);
extern s32 Stub_ReturnZero(BattleMenuChoiceHost *s, s32 a);
extern void UiObj_SendControlEvent(BattleMenuChoiceHost *receiver, u32 eventCode, s32 eventValue);
extern void UiObj_RequestDestroy(BattleMenuChoiceHost *object);
extern void Obj_RequestOpenById(s32 objectId);
extern s32 Obj_IsCurrentById(s32 objectId);
extern s32 Obj_GetChoiceIndexById(s32 windowId);
extern u32 Obj_GetChoiceDisplayRowById(s32 objectId, s32 choiceIndex);
extern void Obj_RequestCloseById(s32 windowId);
extern s32 Obj_GetStateById(s32 windowId);
extern void Obj_DestroyById(s32 *objectIdInOut);
extern s32 UiTextPanel_GetTouchStateById(s32 panelId);

extern void EventScript_SetBattleMenuHelpResumeFlag(s32 battleMenuHelpResumeFlag);
extern s32 EventScript_GetBattleMenuHelpResumeFlag(void);

#pragma opt_propagation off
s32 BattleMenu_HandleChoiceHostMessage(BattleMenuChoiceHost *host, u32 *message)
{
    s32 messageId = message[0];
    switch (messageId) {
    case 1: {
        BattleMenuChoiceConfiguration *initializationParameters = (BattleMenuChoiceConfiguration *)message[1];
        u32 battleSlot;
        gBattleMenuChoiceHost.choiceHost = host;
        battleSlot = initializationParameters->battleSlot;
        host->battleSlot = battleSlot;
        host->unit = BattleSlot_GetProperty(battleSlot, 0x4a);
        host->choiceTypeIndex = initializationParameters->choiceTypeIndex;
        host->choiceControlFlags = initializationParameters->choiceControlFlags;
        host->choiceArgument = initializationParameters->choiceArgument;
        host->publishChoiceResultOnClose = 0;
        host->choiceInputActive = 0;
        host->recreateHostOnDestroy = 0;
        host->targetTileX = initializationParameters->targetTileX;
        host->targetTileY = initializationParameters->targetTileY;
        host->choiceWindowId = -1;
        host->helpTransitionState = 0;
        host->cachedHelpMessageId = 0xffff;
        host->pendingMessageGroupIds[0] = 0xff;
        host->pendingMessageGroupIds[1] = 0xff;
        host->secondaryResourceBudget = initializationParameters->secondaryResourceBudget;
        host->primaryResourceBudget = initializationParameters->primaryResourceBudget;
        MI_CpuFill8(&host->choiceResult, 0, sizeof(BattleMenuChoiceResult));
        MI_CpuFill8(&host->nextChoiceConfiguration, 0, sizeof(BattleMenuChoiceConfiguration));
        MI_CpuFill8(host->disabledChoiceBits, 0, sizeof(host->disabledChoiceBits));
        host->nextChoiceConfiguration.secondaryResourceBudget = host->secondaryResourceBudget;
        host->nextChoiceConfiguration.primaryResourceBudget = host->primaryResourceBudget;
        if (initializationParameters->resetChoiceState) {
            BattleMenu_ResetChoiceState();
        }
        if (initializationParameters->rememberedChoiceValue != 0 && initializationParameters->choiceTypeIndex != 11 && initializationParameters->choiceTypeIndex != 12) {
            gBattleMenuFirstRememberedChoiceValue[initializationParameters->choiceTypeIndex].choiceValue = initializationParameters->rememberedChoiceValue;
            gBattleMenuFirstRememberedChoiceDisplayRow[initializationParameters->choiceTypeIndex].displayRow = initializationParameters->rememberedChoiceDisplayRow;
        }
        gBattleMenuChoiceResult = host->choiceResult;
        BattleMenu_CreateCurrentChoiceList(host, initializationParameters->openSoundEnabled);
        if (host->pendingMessageGroupIds[0] == 0xff) {
            UiObj_SendReadyMessage(host, 0, 0);
        }
        UiObj_SetRect(host, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(host);
        break;
    }
    case 7:
        Obj_RequestOpenById(host->choiceWindowId);
        host->pendingMessageGroupIds[0] = 0xff;
        host->pendingMessageGroupIds[1] = 0xff;
        host->pendingMessageGroupIds[2] = 0xff;
        break;
    case 13:
        switch (message[1]) {
        case 0x8000:
            BattleMenu_UpdateSelectedChoiceText(host);
            if (UiTextPanel_GetStateById(0x10) == 4) {
                s32 helpMessageAvailable;
                helpMessageAvailable = BattleMenu_GetSelectedChoiceHelpMessageId(host) == 0xffff ? 0 : (helpMessageAvailable = 0, 1);
                UiTextPanel_SetNormalBrightnessById(0x10, helpMessageAvailable);
            }
        case 0x8003:
            break;
        default:
            goto end;
        }
        host->helpTransitionState = BattleMenu_ToggleOrUpdateHelpWindow(host, message[1] == 0x8000);
        if (host->helpTransitionState != 0) {
            if (Obj_IsCurrentById(host->choiceWindowId) != 0) {
                Obj_ClearCurrentById(host->choiceWindowId);
            }
        }
        goto end;
    case 8:
        if (host->pendingMessageGroupIds[0] != 0xff && MsgGroup_GetLoadState(host->pendingMessageGroupIds[0]) != 2) goto end;
        if (host->pendingMessageGroupIds[1] != 0xff && MsgGroup_GetLoadState(host->pendingMessageGroupIds[1]) != 2) goto end;
        if (host->pendingMessageGroupIds[2] != 0xff && MsgGroup_GetLoadState(host->pendingMessageGroupIds[2]) != 2) goto end;
        if (host->pendingMessageGroupIds[0] != 0xff || host->pendingMessageGroupIds[1] != 0xff || host->pendingMessageGroupIds[2] != 0xff) {
            UiObj_SendReadyMessage(host, 0, 0);
        }
        if (host->helpTransitionState != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                host->helpTransitionState = 0;
            }
            if (host->helpTransitionState == 0) {
                if (Obj_IsCurrentById(host->choiceWindowId) == 0) {
                    Obj_SetCurrentById(host->choiceWindowId);
                }
            }
            goto end;
        }
        if (host->choiceInputActive != 0) {
            if ((Pad_GetPressed() & 0x800) || UiTextPanel_GetTouchStateById(0x10) == 3) {
                u32 helpTransitionState;
                Sound_PlayMenuEffect(8);
                BattleMenu_UpdateSelectedChoiceText(host);
                UiObj_SendControlEvent(host, 0x8003, Obj_GetSelectedItemById(host->choiceWindowId));
                helpTransitionState = host->helpTransitionState;
                if (helpTransitionState == 6) {
                    EventScript_SetBattleMenuHelpResumeFlag(0);
                } else if (helpTransitionState == 3) {
                    EventScript_SetBattleMenuHelpResumeFlag(1);
                }
                goto end;
            }
        }
        if (host->choiceInputActive != 0) {
            if ((Pad_GetPressed() & 0x400) || UiTextPanel_GetTouchStateById(0x20) == 3) {
                if ((host->choiceControlFlags & 1) != 0) {
                    if (BattleMenu_ProcessRootChoiceExit(host) != 0) goto fe34;
                    goto next;
                } else {
                    Sound_PlayMenuEffect(10);
                }
            }
        }
    next:
        switch (Obj_GetStateById(host->choiceWindowId)) {
        case 7:
            if (host->choiceCount == 0) {
                Sound_PlayMenuEffect(10);
            } else {
                Sound_PlayMenuEffect(1);
                BattleMenu_ProcessChoiceConfirmation(host);
                gBattleMenuFirstRememberedChoiceValue[host->choiceTypeIndex].choiceValue = Obj_GetSelectedItemById(host->choiceWindowId);
                gBattleMenuFirstRememberedChoiceDisplayRow[host->choiceTypeIndex].displayRow = Obj_GetChoiceDisplayRowById(host->choiceWindowId, Obj_GetChoiceIndexById(host->choiceWindowId));
                Obj_RequestCloseById(host->choiceWindowId);
                host->choiceInputActive = 0;
            }
            break;
        case 8:
            Sound_PlayMenuEffect(10);
            break;
        case 9:
            if (BattleMenu_ProcessChoiceCancelRequest(host) != 0) {
            fe34:
                Sound_PlayMenuEffect(4);
                gBattleMenuFirstRememberedChoiceValue[host->choiceTypeIndex].choiceValue = 0;
                gBattleMenuFirstRememberedChoiceDisplayRow[host->choiceTypeIndex].displayRow = 0;
                Obj_RequestCloseById(host->choiceWindowId);
                host->choiceInputActive = 0;
            }
            break;
        case 10:
        case 11:
            if (host->choiceCount != 0) {
                UiObj_SendControlEvent(host, 0x8000, Obj_GetSelectedItemById(host->choiceWindowId));
            }
            break;
        case 2:
            if (EventScript_GetBattleMenuHelpResumeFlag() != 0) {
                if (HelpWindow_IsClosed() != 0) {
                    u32 helpTransitionState;
                    BattleMenu_UpdateSelectedChoiceText(host);
                    UiObj_SendControlEvent(host, 0x8003, Obj_GetSelectedItemById(host->choiceWindowId));
                    helpTransitionState = host->helpTransitionState;
                    if (helpTransitionState == 6) {
                        EventScript_SetBattleMenuHelpResumeFlag(0);
                    } else if (helpTransitionState == 3) {
                        EventScript_SetBattleMenuHelpResumeFlag(1);
                    }
                } else {
                    UiObj_SendControlEvent(host, 0x8000, Obj_GetSelectedItemById(host->choiceWindowId));
                }
            } else {
                UiObj_SendControlEvent(host, 0x8000, Obj_GetSelectedItemById(host->choiceWindowId));
            }
            host->choiceInputActive = 1;
            break;
        case 5:
            Obj_DestroyById(&host->choiceWindowId);
            break;
        case 6:
            if (host->publishChoiceResultOnClose != 0) {
                gBattleMenuChoiceResult = host->choiceResult;
            }
            gBattleMenuChoiceConfiguration.rememberedChoiceValue = gBattleMenuFirstRememberedChoiceValue[host->choiceTypeIndex].choiceValue;
            gBattleMenuChoiceConfiguration.rememberedChoiceDisplayRow = gBattleMenuFirstRememberedChoiceDisplayRow[host->choiceTypeIndex].displayRow;
            UiObj_RequestDestroy(host);
            if (host != 0) {
                host->object.dispatchSuppressed = 1;
            }
            break;
        }
        goto end;
    case 2:
        gBattleMenuChoiceHost.choiceHost = 0;
        if (host->recreateHostOnDestroy != 0) {
            BattleMenu_CreateChoiceHost(&host->nextChoiceConfiguration);
        }
        goto end;
    default:
        return Stub_ReturnZero(host, 0);
    }
end:
    return 0;
}
#pragma opt_propagation reset

extern s32 UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);

s32 BattleMenu_CreateChoiceHost(BattleMenuChoiceConfiguration *configuration)
{
    u32 args[3];
    if (gBattleMenuChoiceHost.choiceHost != 0) {
        return 0;
    }
    args[0] = 0;
    args[1] = (u32)configuration;
    gBattleMenuChoiceConfiguration = *configuration;
    return UiObj_Create(0, sizeof(BattleMenuChoiceHost), BattleMenu_HandleChoiceHostMessage, args);
}

void BattleMenu_CopyChoiceResult(BattleMenuChoiceResult *resultOut)
{
    if (resultOut) {
        *resultOut = gBattleMenuChoiceResult;
    }
}

void BattleMenu_SetChoiceResult(BattleMenuChoiceResult *result)
{
    if (result == 0) { MI_CpuFill8(&gBattleMenuChoiceResult, 0, 16); return; }
    gBattleMenuChoiceResult = *result;
}

void BattleMenu_CopyChoiceConfiguration(BattleMenuChoiceConfiguration *configurationOut)
{
    BattleMenuChoiceConfiguration *currentConfiguration = &gBattleMenuChoiceConfiguration;
    if (configurationOut) {
        *configurationOut = *currentConfiguration;
        configurationOut->resetChoiceState = 0;
    }
}
