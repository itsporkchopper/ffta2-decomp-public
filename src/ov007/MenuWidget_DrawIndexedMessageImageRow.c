#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 visible : 1; u32 pad4 : 9; s16 x; s16 y; } MenuWidgetRowElementAccess;

extern MenuWidgetRowElementAccess *UiElement_FindById(void *p, u32 i);
extern void UiText_SetMessage(MenuWidgetRowElementAccess *b, u32 id, u32 z);
extern u32 MenuWidget_IsMessageImageFlagSet(u32 a);
extern void MenuWidget_ApplyImageStyle(MenuWidgetRowElementAccess *b, u32 a);

u32 MenuWidget_DrawIndexedMessageImageRow(u8 *window, void *rowElements, u32 unused, u32 rowIndex)
{
    u32 rowValue = *(u8 *)(rowIndex + *(u32 *)(window + 0x90));
    MenuWidgetRowElementAccess *messageElement = UiElement_FindById(rowElements, 5);
    MenuWidgetRowElementAccess *b;
    MenuWidgetRowElementAccess *indicatorElement;
    UiText_SetMessage(messageElement, (u16)(rowValue + 0x2710), 0);
    b = UiElement_FindById(rowElements, 0x15);
    messageElement->x = b->x;
    messageElement->y = b->y;
    indicatorElement = UiElement_FindById(rowElements, 0x17);
    { u32 indicatorVisible; switch (MenuWidget_IsMessageImageFlagSet(rowValue)) { default: indicatorVisible = 0; break; case 0: indicatorVisible = 1; } indicatorElement->visible = indicatorVisible; }
    b = UiElement_FindById(rowElements, 0x16);
    b->visible = 1;
    MenuWidget_ApplyImageStyle(b, rowValue);
    return 1;
}
