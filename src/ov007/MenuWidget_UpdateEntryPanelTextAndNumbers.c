#pragma opt_common_subs off
#include "entry_data.h"
#include "menu_widget_kinds.h"
#pragma opt_lifetimes off
#pragma opt_propagation off


extern u32 MenuWidget_GetListContentKind(u32 a);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetMessage(UiElement *textElement, u32 messageId, u32 b);
extern void UiElement_SetVisibleWithChildren(UiElement *element, u8 visible);
extern void UiNumber_SetValue(UiElement *numberElement, u32 formatFlags, u32 value);
extern u32 MenuWidget_GetSavedEntryState(u32 entryId);
extern u32 MenuWidget_GetSavedEntryDisplayValue(u32 entryId);
extern u32 MenuWidget_GetEntryInitialDayCountdown(u32 entryId);
extern u32 MenuWidget_GetEntryRequiredAmount(u32 entryId, u32 applyAdjustments);
extern u32 SaveData_GetFlag(u32 flagIndex);
extern void UiNumber_UpdateDigitImages(UiElement *images, u32 base, u32 fieldWidth, u32 formatFlags, u32 value);
extern void UiImage_SetTextureRectIndex(UiElement *imageElement, u32 textureRectIndex);
extern u8 gMenuWidgetPanelValueElementIds[];
extern u8 gMenuWidgetResourceSource[];
extern u32 gMenuWidgetEntryRequiredAmountAdjustmentEnabled;

#define PANEL_ELEMENT(id) UiElement_FindById(&window->widget.object.elementStorage, id)

#pragma opt_strength_reduction off
void MenuWidget_UpdateEntryPanelTextAndNumbers(MenuWidgetContentPanel *window, s32 displayFlag)
{
    u32 displayedValue;
    UiElement *numberElement;
    u8 *r5;
    UiElement *element;
    u32 elementIndex;

    switch (MenuWidget_GetListContentKind(window->menuKind)) {
    case 0:
        r5 = (u8 *)SystemData_GetMenuEntryDefinition(window->contentId);
        if (r5 == 0) {
            return;
        }
        element = PANEL_ELEMENT(0x2f);
        element->visible = displayFlag;
        if (displayFlag != 0) {
            UiText_SetMessage(element, (u16)(window->contentId + 0x1770), 0);
        }
        numberElement = PANEL_ELEMENT(0x30);
        UiElement_SetVisibleWithChildren(numberElement, displayFlag);
        if (displayFlag != 0) {
            UiNumber_SetValue(numberElement, 0, ((MenuEntryDefinition *)r5)->unk_02);
        }
        elementIndex = 0;
        goto c1;
b1:
        PANEL_ELEMENT(gMenuWidgetPanelValueElementIds[elementIndex])->visible = displayFlag;
        elementIndex++;
c1:
        if (elementIndex < 3) goto b1;
        if (displayFlag != 0) {
            if (gMenuWidgetResourceSource[0] != 2) {
                if (MenuWidget_GetSavedEntryState(window->contentId) == 2) {
                    displayedValue = ((MenuEntryDefinition *)r5)->durationDays;
                } else {
                    displayedValue = MenuWidget_GetSavedEntryDisplayValue(window->contentId);
                }
                if (displayedValue != 0) {
                    UiNumber_UpdateDigitImages(PANEL_ELEMENT(0x39), 0x18, 3, 0, displayedValue);
                } else {
                    elementIndex = 0;
                    goto c2;
b2:
                    UiImage_SetTextureRectIndex(PANEL_ELEMENT(gMenuWidgetPanelValueElementIds[elementIndex]), 0x23);
                    elementIndex++;
c2:
                    if (elementIndex < 3) goto b2;
                }
                UiElement_SetVisibleWithChildren(PANEL_ELEMENT(0x40), 0);
            } else {
                displayedValue = (u8)MenuWidget_GetEntryInitialDayCountdown(window->contentId);
                UiNumber_SetValue(PANEL_ELEMENT(0x4d), 0, displayedValue);
                UiElement_SetVisibleWithChildren(PANEL_ELEMENT(0x38), 0);
            }
        }
        r5 = 0;
        element = PANEL_ELEMENT(0x3c);
        element->visible = (u32)r5;
        switch (window->menuKind) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            numberElement = PANEL_ELEMENT(0x33);
            UiElement_SetVisibleWithChildren(numberElement, displayFlag);
            if (displayFlag != 0) {
                UiNumber_SetValue(numberElement, (u32)r5, MenuWidget_GetEntryRequiredAmount(window->contentId, *(u32 *)(gMenuWidgetResourceSource + 4)));
            }
            break;
        }
        element = PANEL_ELEMENT(0x3f);
        if (displayFlag == 0) {
            r5 = (u8 *)(r5 && 0);
        } else {
            r5 = (u8 *)SaveData_GetFlag((u16)(window->contentId + 0x2e0));
        }
        element->visible = (u32)r5;
        return;
    case 1:
        element = PANEL_ELEMENT(0x2f);
        element->visible = displayFlag;
        if (displayFlag != 0) {
            UiText_SetMessage(element, (u16)(window->contentId + 0x1f40), 0);
        }
        UiElement_SetVisibleWithChildren(PANEL_ELEMENT(0x40), 0);
        return;
    case 2:
        element = PANEL_ELEMENT(0x2f);
        element->visible = displayFlag;
        if (displayFlag != 0) {
            UiText_SetMessage(element, (u16)(window->contentId + 0x2710), 0);
        }
        UiElement_SetVisibleWithChildren(PANEL_ELEMENT(0x40), 0);
        return;
    default:
        return;
    }
}
#pragma opt_strength_reduction reset

#pragma opt_lifetimes reset
#pragma opt_propagation reset
