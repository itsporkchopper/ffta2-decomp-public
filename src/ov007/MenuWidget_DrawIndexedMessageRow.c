#include "menu_widget_kinds.h"


extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetMessage(UiElement *textElement, u32 messageId, u32 z);

u32 MenuWidget_DrawIndexedMessageRow(MenuWidgetList *window, void *rowElements, u32 unused, u32 rowIndex)
{
    u32 messageOffset = *(u8 *)(rowIndex + (u32)window->record.values);
    UiElement *textElement = UiElement_FindById(rowElements, 5);
    UiElement *anchorElement;
    UiText_SetMessage(textElement, (u16)(messageOffset + 0x1f40), 0);
    anchorElement = UiElement_FindById(rowElements, 0x18);
    textElement->x = anchorElement->x;
    textElement->y = anchorElement->y;
    return 1;
}
