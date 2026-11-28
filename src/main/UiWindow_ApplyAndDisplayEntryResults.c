#include "types.h"
typedef struct EntryResultApplicationWindowPrefixView EntryResultApplicationWindowPrefixView;
typedef struct { u16 messageId; u8 rowKind; u8 quantityByte; } EntryResultDisplayRowView;
typedef struct { u8 indicatorOriginXByte; u8 indicatorOriginYByte; u8 animationPhase; u8 phaseTick; } EntryResultCounterIndicatorStateView;
typedef struct { u16 itemId; u8 quantityByte; u8 pad; } EntryResultItemRewardView;
struct EntryResultApplicationWindowPrefixView {
    u8 pad0[0x84]; u16 entryId; u8 resultRowCount; u8 pad87; EntryResultDisplayRowView resultRowsPrefix[3]; u16 h94[0]; u8 pad94[8];
    u16 integerCounterIncrement; u16 equipmentLearningProgressGain; u8 chargeAmountGain; u8 itemResultCount; EntryResultItemRewardView itemResults[4]; u8 pad_b2[0];
    s16 counterChanges[4]; u8 itemIconPaletteIndices[4]; u8 padbe[2]; u32 itemIconTextureBuffer; EntryResultCounterIndicatorStateView counterIndicatorStates[4]; u8 pad_d4[0];
    EntryResultApplicationWindowPrefixView *resultList;
    s32 resultsMessageChildEnabled : 1; s32 hasIntegerCounterRow : 1; s32 fd8_2 : 1; s32 fd8_3 : 1; s32 fd8_r : 28;
};
typedef struct { u32 f0; u16 entryIds[8]; s32 a : 1; s32 b : 1; s32 rest : 30; u8 entryResultCode; } EntryResultApplicationGroupSummaryView;
typedef struct { u8 pad[8]; u32 packedElementAttributes; s16 xPosition; s16 yPosition; u16 width; u8 pad12[10]; u32 f1c; } EntryResultUiElementPrefixView;
typedef struct { u16 changeValueElementId, h2, positiveIndicatorElementId, nonpositiveIndicatorElementId, h8, ha; } EntryResultCounterElementIdSetView;
extern EntryResultCounterElementIdSetView gUiWindowEntryResultCounterElementIds[];
extern u32 (gTextEntryDetailSubstitutionValue);
extern u16 (gTextSubstitutionToken17MessageId);
extern u32 MenuWidget_BuildEntryGroupSummary(u32 entryId, EntryResultApplicationGroupSummaryView *summaryOut);
extern void MenuWidget_GetEntryResultValues(u32 entryId, void *resultValuesOut, s32 includeFourthItemResult);
extern u32 UiWindow_ApplyEntryResultBonus(u32 baseValue, u32 bonusValueKind);
extern void SaveData_AdjustBoundedIntCounter(u32 counterDelta);
extern void *Mem_AllocFromHeap(u32 heapId, s32 byteCount, u32 c, u32 fromFront);
extern void Inventory_AdjustQuantity(u32 itemId, s32 quantityDelta);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *textureDestination, u32 itemId);
extern EntryResultUiElementPrefixView *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiText_SetMessage(void *textElement, u32 messageId, s32 c);
extern s32 Msg_MeasureMaxLineWidth(u32 messageId, u32 b);
extern void UiList_ConfigureGrid(void *listController, s32 columnCount, u32 itemCount, u32 suppressPostLayoutUpdates);
extern void UiNumber_SetValue(void *numberElement, u32 formatFlags, u32 value);
extern void SaveData_AdjustChargeAmountClamped(u32 chargeDelta);
extern u32 AbilityProgress_GetDisplayValue(u32 progressValue);
extern u32 UnitRoster_EvaluateEquipmentLearningProgress(u32 progressIncrement, u32 testOnly);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern u32 SaveData_AdjustSelectedByteCounter(u32 counterIndex, u32 counterDelta);
extern void UiElement_SetImageListPaletteIndex(void *element, u32 paletteIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MenuGraphics_SetEntryResultCounterChanges(void *counterChangeBytes);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void UiWindow_ApplyAndDisplayEntryResults(EntryResultApplicationWindowPrefixView *window)
{
    EntryResultApplicationGroupSummaryView entrySummary;
    u8 counterChangeBytes[4];
    s32 itemResultIndex;
    signed long counterIndex;
    u8 itemRowKind;
    EntryResultDisplayRowView *resultRowsBase;
    void *itemIconWriteAddress;
    EntryResultUiElementPrefixView *layoutElement;
    u32 resultRowByteOffset;
    void *valueElement;
    s32 itemIconBufferByteCount;
    EntryResultDisplayRowView *resultRow;
    EntryResultCounterElementIdSetView *counterElementIds;
    u32 u;
    EntryResultCounterIndicatorStateView *counterIndicator;
    u32 counterValuePaletteIndex;
    u32 counterChangeVisible;
    s32 counterChange;
    MenuWidget_BuildEntryGroupSummary(window->entryId, &entrySummary);
    MenuWidget_GetEntryResultValues(window->entryId, &window->integerCounterIncrement, entrySummary.entryResultCode == 3);
    ((volatile EntryResultApplicationWindowPrefixView *)window)->resultRowCount = 0;
    ((volatile EntryResultApplicationWindowPrefixView *)window)->hasIntegerCounterRow = 0;
    if (window->integerCounterIncrement != 0) {
        EntryResultDisplayRowView *leadingResultRowsBase;
        if (!window->fd8_2) window->integerCounterIncrement = UiWindow_ApplyEntryResultBonus(window->integerCounterIncrement, 0);
        gTextEntryDetailSubstitutionValue = window->integerCounterIncrement;
        leadingResultRowsBase = window->resultRowsPrefix;
        resultRowByteOffset = window->resultRowCount << 2;
        resultRow = &leadingResultRowsBase[window->resultRowCount];
        *(u16 *)((u8 *)leadingResultRowsBase + resultRowByteOffset) = 0xaffa;
        resultRow->rowKind = 0;
        resultRow->quantityByte = 0xff;
        window->resultRowCount++;
        SaveData_AdjustBoundedIntCounter(window->integerCounterIncrement);
        window->hasIntegerCounterRow = 1;
    }
    itemIconBufferByteCount = window->itemResultCount << 7;
    itemIconWriteAddress = (void *)(window->itemIconTextureBuffer = (u32)Mem_AllocFromHeap(5, itemIconBufferByteCount >= 0 ? itemIconBufferByteCount : -itemIconBufferByteCount, 5, 0));
    itemResultIndex = 0;
    goto c1;
b1:
    {
    u32 itemMessageId;
    itemMessageId = window->itemResults[itemResultIndex].itemId + 0x2f8;
    resultRowByteOffset = window->resultRowCount << 2;
    resultRow = &resultRowsBase[window->resultRowCount];
    itemMessageId += 0x2800;
    *(u16 *)((u8 *)resultRowsBase + resultRowByteOffset) = itemMessageId;
    }
    resultRow->rowKind = itemRowKind;
    resultRow->quantityByte = window->itemResults[itemResultIndex].quantityByte;
    window->resultRowCount++;
    Inventory_AdjustQuantity(window->itemResults[itemResultIndex].itemId, (s8)window->itemResults[itemResultIndex].quantityByte);
    window->itemIconPaletteIndices[itemResultIndex] = ItemIcon_CopyTextureAndGetPaletteIndex(itemIconWriteAddress, window->itemResults[itemResultIndex].itemId);
    itemIconWriteAddress = (u8 *)itemIconWriteAddress + 0x80;
    itemResultIndex++;
c1:
    resultRowsBase = window->resultRowsPrefix;
    itemRowKind = 1;
    if (itemResultIndex < window->itemResultCount) goto b1;
    gTextSubstitutionToken17MessageId = window->entryId + 0x770 + 0x1000;
    layoutElement = UiElement_FindById((u8 *)window + 0x24, 0x4a);
    UiText_SetMessage(layoutElement, 0xaff8, 0);
    u = Msg_MeasureMaxLineWidth(0xaff8, layoutElement->f1c);
    u = layoutElement->width - u;
    layoutElement->xPosition = ((s32)u) / 2 + layoutElement->xPosition;
    UiText_SetMessage(UiElement_FindById((u8 *)window + 0x24, 0x49), 0x42a5, 0);
    UiList_ConfigureGrid(window->resultList, ((s16 *)window->resultList)[0x9e / 2], window->resultRowCount, 0);
    UiText_SetMessage(UiElement_FindById((u8 *)window + 0x24, 0x41), 0x42a6, 0);
    valueElement = UiElement_FindById((u8 *)window + 0x24, 0x2e);
    if (!window->fd8_2) window->chargeAmountGain = UiWindow_ApplyEntryResultBonus(window->chargeAmountGain, 2);
    UiNumber_SetValue(valueElement, 0, window->chargeAmountGain);
    SaveData_AdjustChargeAmountClamped(window->chargeAmountGain);
    UiText_SetMessage(UiElement_FindById((u8 *)window + 0x24, 0x42), 0x42a7, 0);
    valueElement = UiElement_FindById((u8 *)window + 0x24, 0x31);
    if (!window->fd8_2) window->equipmentLearningProgressGain = UiWindow_ApplyEntryResultBonus(window->equipmentLearningProgressGain, 1);
    UiNumber_SetValue(valueElement, 0, AbilityProgress_GetDisplayValue(window->equipmentLearningProgressGain));
    window->resultsMessageChildEnabled = UnitRoster_EvaluateEquipmentLearningProgress(window->equipmentLearningProgressGain, 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, 0x61), 0);
    counterIndex = 0;
    goto c2;
b2:
    counterIndicator = &window->counterIndicatorStates[counterIndex];
    counterIndicator->animationPhase = 4;
    counterChange = window->counterChanges[counterIndex];
    counterElementIds = &gUiWindowEntryResultCounterElementIds[counterIndex];
    if (counterChange == 0) {
        counterValuePaletteIndex = 3;
        counterChangeVisible = 0;
    } else {
        counterValuePaletteIndex = 4;
        counterChangeVisible = 1;
        if (SaveData_AdjustSelectedByteCounter(counterIndex & 0xff, counterChange) != 0) counterIndicator->animationPhase = 0;
    }
    valueElement = UiElement_FindById((u8 *)window + 0x24, counterElementIds->changeValueElementId);
    UiElement_SetVisibleWithChildren(valueElement, counterChangeVisible);
    if (counterChangeVisible != 0) UiNumber_SetValue(valueElement, 0, window->counterChanges[counterIndex]);
    UiElement_SetImageListPaletteIndex(valueElement, counterValuePaletteIndex);
    UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)window + 0x24, counterElementIds->h2), counterChangeVisible);
    if (window->counterChanges[counterIndex] > 0) {
        layoutElement = UiElement_FindById((u8 *)window + 0x24, counterElementIds->nonpositiveIndicatorElementId);
        layoutElement->packedElementAttributes &= ~0x400000;
        layoutElement = UiElement_FindById((u8 *)window + 0x24, counterElementIds->positiveIndicatorElementId);
        if (counterIndicator->animationPhase == 4) layoutElement->packedElementAttributes &= ~0x400000;
        counterIndicator->indicatorOriginXByte = layoutElement->xPosition;
        counterIndicator->indicatorOriginYByte = layoutElement->yPosition;
        layoutElement = UiElement_FindById((u8 *)window + 0x24, counterElementIds->ha);
    } else {
        layoutElement = UiElement_FindById((u8 *)window + 0x24, counterElementIds->positiveIndicatorElementId);
        layoutElement->packedElementAttributes &= ~0x400000;
        layoutElement = UiElement_FindById((u8 *)window + 0x24, counterElementIds->nonpositiveIndicatorElementId);
        if (counterIndicator->animationPhase == 4) layoutElement->packedElementAttributes &= ~0x400000;
        counterIndicator->indicatorOriginXByte = layoutElement->xPosition;
        counterIndicator->indicatorOriginYByte = layoutElement->yPosition;
        layoutElement = UiElement_FindById((u8 *)window + 0x24, counterElementIds->h8);
    }
    layoutElement->packedElementAttributes &= ~0x400000;
    counterIndex++;
c2:
    if (counterIndex < 4) goto b2;
    MI_CpuFill8(counterChangeBytes, 0, 4);
    counterChangeBytes[0] = window->counterChanges[0];
    counterChangeBytes[1] = window->counterChanges[1];
    counterChangeBytes[2] = window->counterChanges[2];
    counterChangeBytes[3] = window->counterChanges[3];
    MenuGraphics_SetEntryResultCounterChanges(counterChangeBytes);
}
