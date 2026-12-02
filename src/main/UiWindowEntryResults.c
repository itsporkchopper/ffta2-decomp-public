#include "ui_object.h"
#include "ui_list.h"

typedef struct {
    u16 changeValueElementId;
    u16 changeValueCompanionElementId;
    u16 positiveIndicatorElementId;
    u16 nonpositiveIndicatorElementId;
    u16 nonpositiveHiddenElementId;
    u16 positiveHiddenElementId;
} EntryResultCounterElementIdSetView;

extern void *UiElement_FindById(void *elementStorage, s32 elementId);

const EntryResultCounterElementIdSetView gUiWindowEntryResultCounterElementIds[4] = {
    { 0x35, 0x62, 0x67, 0x68, 0x69, 0x6a },
    { 0x38, 0x6b, 0x70, 0x71, 0x72, 0x73 },
    { 0x3b, 0x74, 0x79, 0x7a, 0x7b, 0x7c },
    { 0x3e, 0x7d, 0x82, 0x83, 0x84, 0x85 },
};

#pragma push
typedef struct EntryResultApplicationWindowPrefixView EntryResultApplicationWindowPrefixView;
typedef struct { u16 messageId; u8 rowKind; u8 quantityByte; } EntryResultDisplayRowView;
typedef struct { u8 indicatorOriginXByte; u8 indicatorOriginYByte; u8 animationPhase; u8 phaseTick; } EntryResultCounterIndicatorStateView;
typedef struct { u16 itemId; u8 quantityByte; u8 pad; } EntryResultItemRewardView;
struct EntryResultApplicationWindowPrefixView {
    u8 pad0[0x84]; u16 entryId; u8 resultRowCount; u8 pad87; EntryResultDisplayRowView resultRowsPrefix[3]; u16 h94[0]; u8 pad94[8];
    u16 integerCounterIncrement; u16 equipmentLearningProgressGain; u8 chargeAmountGain; u8 itemResultCount; EntryResultItemRewardView itemResults[4]; u8 pad_b2[0];
    s16 counterChanges[4]; u8 itemIconPaletteIndices[4]; u8 padbe[2]; u32 itemIconTextureBuffer; EntryResultCounterIndicatorStateView counterIndicatorStates[4]; u8 pad_d4[0];
    UiList *resultList;
    s32 resultsMessageChildEnabled : 1; s32 hasIntegerCounterRow : 1; s32 skipResultBonus : 1; s32 fd8_3 : 1; s32 fd8_r : 28;
};
typedef struct { u32 f0; u16 entryIds[8]; s32 a : 1; s32 b : 1; s32 rest : 30; u8 entryResultCode; } EntryResultApplicationGroupSummaryView;
extern u32 (gTextEntryDetailSubstitutionValue);
extern u16 (gTextSubstitutionToken17MessageId);
extern u32 MenuWidget_BuildEntryGroupSummary(u32 entryId, EntryResultApplicationGroupSummaryView *summaryOut);
extern void MenuWidget_GetEntryResultValues(u32 entryId, void *resultValuesOut, s32 includeFourthItemResult);
extern u32 UiWindow_ApplyEntryResultBonus(u32 baseValue, u32 bonusValueKind);
extern void SaveData_AdjustBoundedIntCounter(u32 counterDelta);
extern void *Mem_AllocFromHeap(u32 heapId, s32 byteCount, u32 unusedParameter, u32 fromFront);
extern void Inventory_AdjustQuantity(u32 itemId, s32 quantityDelta);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *textureDestination, u32 itemId);
extern void UiText_SetMessage(void *textElement, u32 messageId, s32 c);
extern s32 Msg_MeasureMaxLineWidth(u32 messageId, u32 arg);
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
    UiTextElement *layoutElement;
    u32 resultRowByteOffset;
    void *valueElement;
    s32 itemIconBufferByteCount;
    EntryResultDisplayRowView *resultRow;
    const EntryResultCounterElementIdSetView *counterElementIds;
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
        if (!window->skipResultBonus) window->integerCounterIncrement = UiWindow_ApplyEntryResultBonus(window->integerCounterIncrement, 0);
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
    layoutElement = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x4a);
    UiText_SetMessage(layoutElement, 0xaff8, 0);
    u = Msg_MeasureMaxLineWidth(0xaff8, layoutElement->unk_1c);
    u = layoutElement->header.widthBits - u;
    layoutElement->header.x = ((s32)u) / 2 + layoutElement->header.x;
    UiText_SetMessage(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x49), 0x42a5, 0);
    UiList_ConfigureGrid(window->resultList, window->resultList->columnCount, window->resultRowCount, 0);
    UiText_SetMessage(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x41), 0x42a6, 0);
    valueElement = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x2e);
    if (!window->skipResultBonus) window->chargeAmountGain = UiWindow_ApplyEntryResultBonus(window->chargeAmountGain, 2);
    UiNumber_SetValue(valueElement, 0, window->chargeAmountGain);
    SaveData_AdjustChargeAmountClamped(window->chargeAmountGain);
    UiText_SetMessage(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x42), 0x42a7, 0);
    valueElement = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x31);
    if (!window->skipResultBonus) window->equipmentLearningProgressGain = UiWindow_ApplyEntryResultBonus(window->equipmentLearningProgressGain, 1);
    UiNumber_SetValue(valueElement, 0, AbilityProgress_GetDisplayValue(window->equipmentLearningProgressGain));
    window->resultsMessageChildEnabled = UnitRoster_EvaluateEquipmentLearningProgress(window->equipmentLearningProgressGain, 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x61), 0);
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
    valueElement = UiElement_FindById(&((UiObj *)window)->elementStorage, counterElementIds->changeValueElementId);
    UiElement_SetVisibleWithChildren(valueElement, counterChangeVisible);
    if (counterChangeVisible != 0) UiNumber_SetValue(valueElement, 0, window->counterChanges[counterIndex]);
    UiElement_SetImageListPaletteIndex(valueElement, counterValuePaletteIndex);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&((UiObj *)window)->elementStorage, counterElementIds->changeValueCompanionElementId), counterChangeVisible);
    if (window->counterChanges[counterIndex] > 0) {
        layoutElement = UiElement_FindById(&((UiObj *)window)->elementStorage, counterElementIds->nonpositiveIndicatorElementId);
        layoutElement->header.flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        layoutElement = UiElement_FindById(&((UiObj *)window)->elementStorage, counterElementIds->positiveIndicatorElementId);
        if (counterIndicator->animationPhase == 4) layoutElement->header.flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        counterIndicator->indicatorOriginXByte = layoutElement->header.x;
        counterIndicator->indicatorOriginYByte = layoutElement->header.y;
        layoutElement = UiElement_FindById(&((UiObj *)window)->elementStorage, counterElementIds->positiveHiddenElementId);
    } else {
        layoutElement = UiElement_FindById(&((UiObj *)window)->elementStorage, counterElementIds->positiveIndicatorElementId);
        layoutElement->header.flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        layoutElement = UiElement_FindById(&((UiObj *)window)->elementStorage, counterElementIds->nonpositiveIndicatorElementId);
        if (counterIndicator->animationPhase == 4) layoutElement->header.flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        counterIndicator->indicatorOriginXByte = layoutElement->header.x;
        counterIndicator->indicatorOriginYByte = layoutElement->header.y;
        layoutElement = UiElement_FindById(&((UiObj *)window)->elementStorage, counterElementIds->nonpositiveHiddenElementId);
    }
    layoutElement->header.flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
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
#pragma pop

#pragma push
typedef struct { u8 indicatorOriginXByte; u8 indicatorOriginYByte; u8 animationPhase; u8 phaseTick; } UiEntryResultCounterIndicatorAnimationStateView;
typedef struct { u8 pad[0x24]; u8 elementStorage[0x8e]; s16 counterChanges[4]; UiEntryResultCounterIndicatorAnimationStateView e[4]; } UiEntryResultCounterAnimationPrefixView;
extern const u8 gUiWindowEntryResultCounterPhaseDurationsStorage[];
extern const s16 gFxSinCosTable[];
extern s32 _s32_div_f(s32 dividend, s32 divisor);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiWindow_AnimateEntryResultCounterIndicators(UiEntryResultCounterAnimationPrefixView *window)
{
    UiElement *indicatorElement;
    s32 counterIndex;
    UiEntryResultCounterIndicatorAnimationStateView *indicatorState;
    const EntryResultCounterElementIdSetView *counterElementIds;
    UiEntryResultCounterAnimationPrefixView *animationWindow;
    s32 indicatorYOffset;
    u32 bounceAngle;
    u32 phaseDurationTicks;
    s32 counterChange;
    animationWindow = window;
    counterIndex = 0;
    goto cond;
body:
    counterChange = animationWindow->counterChanges[counterIndex];
    if (counterChange == 0) goto next;
    indicatorState = &((UiEntryResultCounterIndicatorAnimationStateView *)((u8 *)animationWindow + 0xc4))[counterIndex];
    if (indicatorState->animationPhase == 4) goto next;
    counterElementIds = &gUiWindowEntryResultCounterElementIds[counterIndex];
    phaseDurationTicks = gUiWindowEntryResultCounterPhaseDurationsStorage[indicatorState->animationPhase];
    switch (indicatorState->animationPhase) {
    case 0:
        bounceAngle = (u16)_s32_div_f(indicatorState->phaseTick << 14, phaseDurationTicks);
        break;
    case 1:
        bounceAngle = (u16)_s32_div_f((phaseDurationTicks - indicatorState->phaseTick) << 14, phaseDurationTicks);
        break;
    case 2:
        bounceAngle = 0;
        break;
    }
    indicatorYOffset = (gFxSinCosTable[((s32)bounceAngle >> 4) * 2] * 4) / 0x1000;
    if (counterChange > 0) {
        indicatorElement = UiElement_FindById(animationWindow->elementStorage, counterElementIds->positiveIndicatorElementId);
        indicatorYOffset = -indicatorYOffset;
    } else {
        indicatorElement = UiElement_FindById(animationWindow->elementStorage, counterElementIds->nonpositiveIndicatorElementId);
    }
    indicatorElement->y = indicatorState->indicatorOriginYByte + indicatorYOffset;
    if (++indicatorState->phaseTick >= phaseDurationTicks) {
        indicatorState->phaseTick = 0;
        if (++indicatorState->animationPhase == 3) indicatorState->animationPhase = 0;
    }
next:
    counterIndex++;
cond:
    if (counterIndex < 4) goto body;
}
#pragma pop
