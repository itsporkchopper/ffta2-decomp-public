#pragma opt_common_subs off
#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct MenuWidgetPanelElementVisibilityAccess {
    u32 pad[2];
    u32 lo : 22;
    u32 visible : 1;
    u32 hi : 9;
} MenuWidgetPanelElementVisibilityAccess;

extern u32 MenuWidget_GetListContentKind(u32 a);
extern u8 *SystemData_GetMenuEntryDefinition(u32 a);
extern MenuWidgetPanelElementVisibilityAccess *UiElement_FindById(void *a, u32 b);
extern void UiText_SetMessage(MenuWidgetPanelElementVisibilityAccess *o, u32 a, u32 b);
extern void UiElement_SetVisibleWithChildren(MenuWidgetPanelElementVisibilityAccess *o, u8 a);
extern void UiNumber_SetValue(MenuWidgetPanelElementVisibilityAccess *o, u32 a, u32 b);
extern u32 MenuWidget_GetSavedEntryState(u32 a);
extern u32 MenuWidget_GetSavedEntryDisplayValue(u32 a);
extern u32 MenuWidget_GetEntryInitialDayCountdown(u32 a);
extern u32 MenuWidget_GetEntryRequiredAmount(u32 a, u32 b);
extern u32 SaveData_GetFlag(u32 a);
extern void UiNumber_UpdateDigitImages(MenuWidgetPanelElementVisibilityAccess *o, u32 a, u32 b, u32 c, u32 d);
extern void UiImage_SetTextureRectIndex(MenuWidgetPanelElementVisibilityAccess *o, u32 a);
extern u8 gMenuWidgetPanelValueElementIds[];
extern u8 gMenuWidgetResourceSource[];
extern u32 gMenuWidgetEntryRequiredAmountAdjustmentEnabled;

#define G(id) UiElement_FindById(window + 0x24, id)

#pragma opt_strength_reduction off
void MenuWidget_UpdateEntryPanelTextAndNumbers(u8 *window, s32 displayFlag)
{
    u32 displayedValue;
    MenuWidgetPanelElementVisibilityAccess *numberElement;
    u8 *r5;
    MenuWidgetPanelElementVisibilityAccess *element;
    u32 elementIndex;

    switch (MenuWidget_GetListContentKind(window[0x84])) {
    case 0:
        r5 = SystemData_GetMenuEntryDefinition(*(u16 *)(window + 0x86));
        if (r5 == 0) {
            return;
        }
        element = G(0x2f);
        element->visible = displayFlag;
        if (displayFlag != 0) {
            UiText_SetMessage(element, (u16)(*(u16 *)(window + 0x86) + 0x1770), 0);
        }
        numberElement = G(0x30);
        UiElement_SetVisibleWithChildren(numberElement, displayFlag);
        if (displayFlag != 0) {
            UiNumber_SetValue(numberElement, 0, r5[2]);
        }
        elementIndex = 0;
        goto c1;
b1:
        G(gMenuWidgetPanelValueElementIds[elementIndex])->visible = displayFlag;
        elementIndex++;
c1:
        if (elementIndex < 3) goto b1;
        if (displayFlag != 0) {
            if (gMenuWidgetResourceSource[0] != 2) {
                if (MenuWidget_GetSavedEntryState(*(u16 *)(window + 0x86)) == 2) {
                    displayedValue = r5[0x10];
                } else {
                    displayedValue = MenuWidget_GetSavedEntryDisplayValue(*(u16 *)(window + 0x86));
                }
                if (displayedValue != 0) {
                    UiNumber_UpdateDigitImages(G(0x39), 0x18, 3, 0, displayedValue);
                } else {
                    elementIndex = 0;
                    goto c2;
b2:
                    UiImage_SetTextureRectIndex(G(gMenuWidgetPanelValueElementIds[elementIndex]), 0x23);
                    elementIndex++;
c2:
                    if (elementIndex < 3) goto b2;
                }
                UiElement_SetVisibleWithChildren(G(0x40), 0);
            } else {
                displayedValue = (u8)MenuWidget_GetEntryInitialDayCountdown(*(u16 *)(window + 0x86));
                UiNumber_SetValue(G(0x4d), 0, displayedValue);
                UiElement_SetVisibleWithChildren(G(0x38), 0);
            }
        }
        r5 = 0;
        element = G(0x3c);
        element->visible = (u32)r5;
        switch (window[0x84]) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            numberElement = G(0x33);
            UiElement_SetVisibleWithChildren(numberElement, displayFlag);
            if (displayFlag != 0) {
                UiNumber_SetValue(numberElement, (u32)r5, MenuWidget_GetEntryRequiredAmount(*(u16 *)(window + 0x86), *(u32 *)(gMenuWidgetResourceSource + 4)));
            }
            break;
        }
        element = G(0x3f);
        if (displayFlag == 0) {
            r5 = (u8 *)(r5 && 0);
        } else {
            r5 = (u8 *)SaveData_GetFlag((u16)(*(u16 *)(window + 0x86) + 0x2e0));
        }
        element->visible = (u32)r5;
        return;
    case 1:
        element = G(0x2f);
        element->visible = displayFlag;
        if (displayFlag != 0) {
            UiText_SetMessage(element, (u16)(*(u16 *)(window + 0x86) + 0x1f40), 0);
        }
        UiElement_SetVisibleWithChildren(G(0x40), 0);
        return;
    case 2:
        element = G(0x2f);
        element->visible = displayFlag;
        if (displayFlag != 0) {
            UiText_SetMessage(element, (u16)(*(u16 *)(window + 0x86) + 0x2710), 0);
        }
        UiElement_SetVisibleWithChildren(G(0x40), 0);
        return;
    default:
        return;
    }
}
#pragma opt_strength_reduction reset

#pragma opt_lifetimes reset
#pragma opt_propagation reset
