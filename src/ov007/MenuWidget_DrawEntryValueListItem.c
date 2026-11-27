#pragma opt_propagation off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 visible : 1; } MenuWidgetEntryValueElementVisibilityView;

extern MenuWidgetEntryValueElementVisibilityView *UiElement_FindById(void *elementTable, u32 elementId);
extern u8 *SystemData_GetMenuEntryDefinition(u32 entryId);
extern u32 MenuWidget_IsEntryFlagSet(u32 entryId);
extern void UiText_SetMessage(MenuWidgetEntryValueElementVisibilityView *textElement, u32 messageId, u32 z);
extern void UiNumber_SetValue(MenuWidgetEntryValueElementVisibilityView *numberElement, u32 formatFlags, u32 value);
extern u32 MenuWidget_GetSavedEntryState(u32 entryId);
extern u32 MenuWidget_GetSavedEntryDisplayValue(u32 entryId);
extern u32 MenuWidget_GetEntryRequiredAmount(u32 entryId, u32 applyAdjustments);
extern void UiImage_SetTextureRectIndex(MenuWidgetEntryValueElementVisibilityView *imageElement, u32 rectIndex);
extern u32 MenuWidget_IsEntryDispatchAllowed(u32 entryId);
extern u32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32 entryId);
extern u8 gMenuWidgetEntryValueZeroPlaceholderElementIds[];
extern u32 gMenuWidgetResourceSource[];

u32 MenuWidget_DrawEntryValueListItem(u8 *listWindow, void *rowElements, u32 unused, u32 rowIndex)
{
    MenuWidgetEntryValueElementVisibilityView *element;
    u32 entryId;
    u8 *entryDefinition;
    u32 v;
    s32 placeholderIndex;
    entryId = ((u16 *)*(u32 *)(listWindow + 0x90))[rowIndex];
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0) {
        return 0;
    }
    element = UiElement_FindById(rowElements, 4);
    element->visible = MenuWidget_IsEntryFlagSet(entryId) != 0;
    element = UiElement_FindById(rowElements, 5);
    UiText_SetMessage(element, (u16)(entryId + 0x1770), 0);
    element = UiElement_FindById(rowElements, 7);
    UiNumber_SetValue(element, 0, entryDefinition[2]);
    if (MenuWidget_GetSavedEntryState(entryId) == 2) {
        v = entryDefinition[0x10];
    } else {
        v = MenuWidget_GetSavedEntryDisplayValue(entryId);
    }
    if (v != 0) {
        element = UiElement_FindById(rowElements, 0xa);
        UiNumber_SetValue(element, 0, v);
    } else {
        placeholderIndex = 0;
        goto cond;
body:
        element = UiElement_FindById(rowElements, gMenuWidgetEntryValueZeroPlaceholderElementIds[placeholderIndex]);
        UiImage_SetTextureRectIndex(element, 0x23);
        placeholderIndex++;
cond:
        if ((u32)placeholderIndex < 3) goto body;
    }
    v = 0;
    element = UiElement_FindById(rowElements, 6);
    element->visible = v;
    switch (listWindow[0x88]) {
    case 1:
    case 2:
    case 3:
    case 6:
        v = MenuWidget_GetEntryRequiredAmount(entryId, gMenuWidgetResourceSource[1]);
        element = UiElement_FindById(rowElements, 0xe);
        UiNumber_SetValue(element, 0, v);
        break;
    case 4:
    case 5:
        if (MenuWidget_IsEntryDispatchAllowed(entryId) != 0) {
            element = UiElement_FindById(rowElements, 0x13);
            element->visible = 1;
            UiImage_SetTextureRectIndex(element, 8);
            if (MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(entryId) != 0) {
                UiImage_SetTextureRectIndex(element, 7);
            }
        }
        break;
    }
    return 1;
}
#pragma opt_propagation reset
