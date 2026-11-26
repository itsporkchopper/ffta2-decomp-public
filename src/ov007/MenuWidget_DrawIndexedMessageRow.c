#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; s16 x; s16 y; } MenuWidgetElementPositionView;

extern MenuWidgetElementPositionView *UiElement_FindById(void *p, u32 i);
extern void UiText_SetMessage(MenuWidgetElementPositionView *b, u32 id, u32 z);

u32 MenuWidget_DrawIndexedMessageRow(u8 *window, void *rowElements, u32 unused, u32 rowIndex)
{
    u32 messageOffset = *(u8 *)(rowIndex + *(u32 *)(window + 0x90));
    MenuWidgetElementPositionView *textElement = UiElement_FindById(rowElements, 5);
    MenuWidgetElementPositionView *anchorElement;
    UiText_SetMessage(textElement, (u16)(messageOffset + 0x1f40), 0);
    anchorElement = UiElement_FindById(rowElements, 0x18);
    textElement->x = anchorElement->x;
    textElement->y = anchorElement->y;
    return 1;
}
