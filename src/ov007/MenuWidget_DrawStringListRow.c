#include "menu_widget_kinds.h"
extern UiElement *UiElement_FindById(u32 elementStorage, u32 elementId);
extern void UiText_SetString(UiElement *textElement, u32 encodedText, u32 textAux);
u32 MenuWidget_DrawStringListRow(MenuWidgetContentLists *window, u32 rowElements, u32 unused, u32 rowIndex) {
    UiElement *textElement;
    if (!window->viewFlags.contentViewEnabled) {
        return 0;
    }
    if (window->viewIndex != 0) {
        return 0;
    }
    textElement = UiElement_FindById(rowElements, 0);
    UiText_SetString(textElement, window->stringSegments[rowIndex], window->stringTextAux);
    if (window->viewFlags.contentElementsHidden) {
        textElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        window->stringList->hasScrollableRows = 0;
        window->stringList->flagsWord &= ~UI_LIST_FLAG_SCROLLBAR_ENABLED;
    }
    return 1;
}
