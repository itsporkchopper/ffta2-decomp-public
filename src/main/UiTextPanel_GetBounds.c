#include "types.h"

typedef struct UiTextPanelBoundsElementPrefixView {
    u8 pad0[0xc];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} UiTextPanelBoundsElementPrefixView;

typedef struct UiTextPanelBoundsObjectPrefixView {
    u8 pad0[0x1c];
    s16 xPosition;
    s16 yPosition;
    u8 pad20[4];
    u8 f24[0x58];
    s32 f7c;
    u8 pad80;
    u8 f81;
    u8 pad82[4];
    s8 f86;
} UiTextPanelBoundsObjectPrefixView;

typedef struct UiTextPanelBounds32 {
    s32 x;
    s32 y;
    s32 right;
    s32 bottom;
} UiTextPanelBounds32;

extern UiTextPanelBoundsElementPrefixView *UiElement_FindById(void *elementStorage, s32 elementId);

void UiTextPanel_GetBounds(UiTextPanelBoundsObjectPrefixView *panel, UiTextPanelBounds32 *boundsOut)
{
    UiTextPanelBoundsElementPrefixView *firstElement;
    UiTextPanelBoundsElementPrefixView *secondElement;

    if (panel == 0) return;
    firstElement = UiElement_FindById(panel->f24, 0);
    secondElement = UiElement_FindById(panel->f24, 1);
    if (boundsOut == 0) return;
    if (panel->f86 != 0) {
        boundsOut->x = panel->xPosition + secondElement->x;
        boundsOut->y = panel->yPosition + secondElement->y - 2;
        boundsOut->right = firstElement->width + (boundsOut->x + secondElement->width);
        boundsOut->bottom = boundsOut->y + secondElement->height + 2;
        if ((panel->f7c == 0x11 && panel->f81 == 0) || (panel->f7c == 0x13 && panel->f81 == 0)) {
            boundsOut->y = boundsOut->y - 0x20;
        }
    } else {
        boundsOut->x = panel->xPosition + firstElement->x;
        boundsOut->y = panel->yPosition + firstElement->y - 2;
        boundsOut->right = secondElement->width + (boundsOut->x + firstElement->width);
        boundsOut->bottom = boundsOut->y + firstElement->height + 2;
    }
}
