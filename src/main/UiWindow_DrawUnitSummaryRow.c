#include "ui_element.h"

typedef struct UiUnitSummaryWindowPrefixView {
    u8 pad0[0x80];
    s32 unit;
} UiUnitSummaryWindowPrefixView;

extern s32 gTextEntryDetailSubstitutionValue;

extern UiElement *UiElement_FindById(void *elementStorage, s32 n);
extern void UiText_SetMessage(UiElement *e, u32 a, s32 z);
extern s32 UiWindow_GetUnitSummaryRowItemAndFlag(UiUnitSummaryWindowPrefixView *summaryWindow, u32 idx, s32 *out);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);

s32 UiWindow_DrawUnitSummaryRow(UiUnitSummaryWindowPrefixView *summaryWindow, void *elementStorage, s32 unused, u32 rowIndex)
{
    s32 rowFlag;
    UiElement *textElement;
    s32 itemId;
    u32 messageId;

    textElement = UiElement_FindById(elementStorage, 2);
    UiText_SetMessage(textElement, (u16)(rowIndex + 0x23b7), 0);
    itemId = UiWindow_GetUnitSummaryRowItemAndFlag(summaryWindow, rowIndex, &rowFlag);
    textElement->dimmed = (rowFlag != 0);
    textElement = UiElement_FindById(elementStorage, 3);
    messageId = 0x23bd;
    if (Unit_GetProperty(summaryWindow->unit, 6) != 0x80 && itemId != 0xffff) {
        if (rowIndex == 5) {
            messageId = messageId + 1;
            gTextEntryDetailSubstitutionValue = itemId;
        } else {
            messageId = (u16)(itemId + 0x2af8);
        }
    }
    UiText_SetMessage(textElement, messageId, 0);
    textElement->dimmed = (rowFlag != 0);
    return 1;
}
