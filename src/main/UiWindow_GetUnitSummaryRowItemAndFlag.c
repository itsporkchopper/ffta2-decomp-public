#include "types.h"

typedef struct UiUnitSummaryWindowPrefixView {
    u8 pad0[0x7c];
    s32 itemVisibilityMode;
    s32 unit;
    u8 pad84;
    u8 stockItemIndex;
} UiUnitSummaryWindowPrefixView;

extern const u8 gUiWindowUnitSummaryRowEventTemplatePropertyIds[];
extern const u8 gUiWindowUnitSummaryItemVisibilityMasks[];

extern s32 Unit_GetEventTemplateProperty(s32 unit, s32 propertyId);
extern s32 Unit_GetStockRecordItemAtIndex(s32 stockRecordId, s32 b);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 BattleSlot_GetProperty(s32 battleSlot, s32 b);

s32 UiWindow_GetUnitSummaryRowItemAndFlag(UiUnitSummaryWindowPrefixView *summaryWindow, u32 rowIndex, s32 *rowFlagOut)
{
    s32 stockRecordId;
    s32 itemId;
    s32 battleSlot;

    stockRecordId = Unit_GetEventTemplateProperty(summaryWindow->unit, gUiWindowUnitSummaryRowEventTemplatePropertyIds[rowIndex]);
    itemId = Unit_GetStockRecordItemAtIndex(stockRecordId, summaryWindow->stockItemIndex);
    battleSlot = Unit_GetProperty(summaryWindow->unit, 1);
    *rowFlagOut = 0;
    switch (rowIndex) {
    case 0:
    case 1:
    case 2:
    case 3:
        if ((u32)BattleSlot_GetProperty(battleSlot, 0x3d) >= 4) *rowFlagOut = 1;
        break;
    case 4:
        if (BattleSlot_GetProperty(battleSlot, 0x3c) != 0) *rowFlagOut = 1;
        break;
    case 5:
        if (BattleSlot_GetProperty(battleSlot, 0x3e) != 0) *rowFlagOut = 1;
        break;
    }
    if ((gUiWindowUnitSummaryItemVisibilityMasks[summaryWindow->itemVisibilityMode] & (1 << rowIndex)) == 0) itemId = 0xffff;
    return itemId;
}
