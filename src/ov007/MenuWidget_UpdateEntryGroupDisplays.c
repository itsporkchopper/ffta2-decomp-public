#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "menu_widget_kinds.h"
typedef struct {
    u16 messageOffset;
    u8 displayedValue;
    u8 pad;
} MenuWidgetEntryGroupDisplayItem;
typedef struct {
    u8 itemCount;
    u8 pad;
    MenuWidgetEntryGroupDisplayItem items[4];
} MenuWidgetEntryGroupDisplayStorage;
extern u8 gMenuWidgetEntryGroup0DisplayRowsStorage[];
extern u8 gMenuWidgetEntryGroup0DisplayHeader[];
extern u8 gMenuWidgetEntryGroup1DisplayPreset[];
extern u8 gMenuWidgetEntryGroup2DisplayHeaderAndRowsStorage[];
extern u32 ResourceLoad_GetItemIconTexture(u32 group);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiImage_SetTexture(void *imageElement, u32 texture);
extern void UiText_Clear(void *textElement);
extern void MenuWidget_UpdateEntryGroupDisplay(MenuWidgetContentLists *window, u32 mode, void *displayLayout, void *displayStorage, u32 flag);

void MenuWidget_UpdateEntryGroupDisplays(MenuWidgetContentLists *window, u32 displayFlag) {
    MenuWidgetEntryGroupDisplayStorage displayStorage;
    signed long itemIndex;
    UiElement *textElement;
    u32 loadedResource;
    if (window->entryGroupSource == 0) {
        return;
    }
    loadedResource = ResourceLoad_GetItemIconTexture((u32)window->resourceLoadGroup);
    displayStorage.itemCount = window->entryGroupSource->itemRequirementCount;
    itemIndex = 0;
    goto C1;
B1:
    displayStorage.items[itemIndex].messageOffset = window->entryGroupSource->itemRequirements[itemIndex].itemId;
    displayStorage.items[itemIndex].displayedValue = window->entryGroupSource->itemRequirements[itemIndex].requiredCount;
    UiImage_SetTexture(UiElement_FindById(&window->widget.object.elementStorage, *(u16 *)(gMenuWidgetEntryGroup0DisplayRowsStorage + itemIndex * 10)), loadedResource);
    itemIndex++;
C1:
    if (itemIndex < displayStorage.itemCount) goto B1;
    goto F1;
G1:
    displayStorage.items[itemIndex].displayedValue = 0xff;
    itemIndex++;
F1:
    if (itemIndex < 4) goto G1;
    MenuWidget_UpdateEntryGroupDisplay(window, 0, gMenuWidgetEntryGroup0DisplayHeader, &displayStorage, displayFlag);
    displayStorage.itemCount = window->entryGroupSource->valueRequirementCount;
    itemIndex = 0;
    goto C2;
B2:
    displayStorage.items[itemIndex].messageOffset = window->entryGroupSource->valueRequirements[itemIndex].savedValueIndex;
    displayStorage.items[itemIndex].displayedValue = window->entryGroupSource->valueRequirements[itemIndex].requiredValue;
    itemIndex++;
C2:
    if (itemIndex < displayStorage.itemCount) goto B2;
    goto F2;
G2:
    displayStorage.items[itemIndex].displayedValue = 0xff;
    itemIndex++;
F2:
    if (itemIndex < 4) goto G2;
    MenuWidget_UpdateEntryGroupDisplay(window, 1, gMenuWidgetEntryGroup1DisplayPreset, &displayStorage, displayFlag);
    displayStorage.itemCount = window->entryGroupSource->evaluationGroupCount;
    itemIndex = 0;
    goto C3;
B3:
    displayStorage.items[itemIndex].messageOffset = window->entryGroupSource->evaluationGroupIds[itemIndex];
    displayStorage.items[itemIndex].displayedValue = 0xff;
    itemIndex++;
C3:
    if (itemIndex < displayStorage.itemCount) goto B3;
    goto F3;
G3:
    displayStorage.items[itemIndex].displayedValue = 0xff;
    itemIndex++;
F3:
    if (itemIndex < 4) goto G3;
    MenuWidget_UpdateEntryGroupDisplay(window, 2, gMenuWidgetEntryGroup2DisplayHeaderAndRowsStorage, &displayStorage, displayFlag);
    textElement = UiElement_FindById(&window->widget.object.elementStorage, 0x3f);
    textElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
    UiText_Clear(textElement);
    textElement = UiElement_FindById(&window->widget.object.elementStorage, 0x40);
    textElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
    UiText_Clear(textElement);
}
