#include "menu_widget_kinds.h"


extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetMessage(UiElement *textElement, u32 messageId, u32 z);
extern u32 MenuWidget_IsMessageImageFlagSet(u32 messageImageId);
extern void MenuWidget_ApplyImageStyle(UiElement *imageElement, u32 messageImageId);

u32 MenuWidget_DrawIndexedMessageImageRow(MenuWidgetList *window, void *rowElements, u32 unused, u32 rowIndex)
{
    u32 messageImageId = *(u8 *)(rowIndex + (u32)window->record.values);
    UiElement *messageElement = UiElement_FindById(rowElements, 5);
    UiElement *b;
    UiElement *indicatorElement;
    UiText_SetMessage(messageElement, (u16)(messageImageId + 0x2710), 0);
    b = UiElement_FindById(rowElements, 0x15);
    messageElement->x = b->x;
    messageElement->y = b->y;
    indicatorElement = UiElement_FindById(rowElements, 0x17);
    { u32 indicatorVisible; switch (MenuWidget_IsMessageImageFlagSet(messageImageId)) { default: indicatorVisible = 0; break; case 0: indicatorVisible = 1; } indicatorElement->visible = indicatorVisible; }
    b = UiElement_FindById(rowElements, 0x16);
    b->visible = 1;
    MenuWidget_ApplyImageStyle(b, messageImageId);
    return 1;
}
