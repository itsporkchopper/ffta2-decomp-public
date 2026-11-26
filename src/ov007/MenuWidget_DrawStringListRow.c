#include "types.h"
typedef struct {
    u32 pad0[2];
    u32 f8;
} MenuWidgetTextElementView;
typedef struct {
    u8 pad[0x87];
    u8 f87;
    u8 pad2[0x1dc - 0x88];
    u32 f1dc;
    u32 f1e0[1];
    u8 pad3[0x2ec - 0x1e4];
    u32 f0 : 1;
    s32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    s32 f6 : 1;
    u8 pad4[0x3e4 - 0x2f0];
    u8 *listState;
} MenuWidgetStringListWindowView;
extern MenuWidgetTextElementView *UiElement_FindById(u32 a, u32 b);
extern void UiText_SetString(MenuWidgetTextElementView *r, u32 a, u32 b);
u32 MenuWidget_DrawStringListRow(MenuWidgetStringListWindowView *window, u32 rowElements, u32 c, u32 rowIndex) {
    MenuWidgetTextElementView *textElement;
    if (!window->f1) {
        return 0;
    }
    if (window->f87 != 0) {
        return 0;
    }
    textElement = UiElement_FindById(rowElements, 0);
    UiText_SetString(textElement, ((u32 *)((u8 *)window + rowIndex * 4))[0x1e0 / 4], window->f1dc);
    if (window->f6) {
        textElement->f8 &= ~0x400000;
        *(u16 *)(window->listState + 0xaa) = 0;
        *(u32 *)(window->listState + 0xc4) &= ~0x80;
    }
    return 1;
}
