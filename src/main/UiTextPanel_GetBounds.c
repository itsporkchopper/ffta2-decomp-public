#include "ui_object.h"

typedef struct UiTextPanelBoundsObjectPrefixView {
    UiObj base;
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

extern UiElement *UiElement_FindById(void *elementStorage, s32 elementId);

void UiTextPanel_GetBounds(UiTextPanelBoundsObjectPrefixView *panel, UiTextPanelBounds32 *boundsOut)
{
    UiElement *firstElement;
    UiElement *secondElement;

    if (panel == 0) return;
    firstElement = UiElement_FindById(&panel->base.elementStorage, 0);
    secondElement = UiElement_FindById(&panel->base.elementStorage, 1);
    if (boundsOut == 0) return;
    if (panel->f86 != 0) {
        boundsOut->x = panel->base.x + secondElement->x;
        boundsOut->y = panel->base.y + secondElement->y - 2;
        boundsOut->right = firstElement->widthBits + (boundsOut->x + secondElement->widthBits);
        boundsOut->bottom = boundsOut->y + secondElement->heightBits + 2;
        if ((panel->f7c == 0x11 && panel->f81 == 0) || (panel->f7c == 0x13 && panel->f81 == 0)) {
            boundsOut->y = boundsOut->y - 0x20;
        }
    } else {
        boundsOut->x = panel->base.x + firstElement->x;
        boundsOut->y = panel->base.y + firstElement->y - 2;
        boundsOut->right = secondElement->widthBits + (boundsOut->x + firstElement->widthBits);
        boundsOut->bottom = boundsOut->y + firstElement->heightBits + 2;
    }
}
