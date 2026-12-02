#include "menu_widget_grid.h"

const u32 gMenuWidgetMaskedIconListElementIds[8] = { 2, 9, 8, 7, 6, 5, 4, 3 };
extern UiElement *UiElement_FindById(u8 *elementStorage, u32 elementId);
extern void MenuWidget_GetIconGridCellRectangle(MenuWidgetMaskedIconList *iconGrid, u32 cellIndex, s16 *rectangleOut);
extern void UiImage_SetTextureRectIndex(UiElement *imageElement, u32 textureRectIndex);
extern void UiImage_SetPaletteIndex(UiElement *imageElement, u32 paletteIndex);

#pragma opt_lifetimes off
BOOL MenuWidget_DrawMaskedIconListItem(MenuWidgetMaskedIconList *iconGrid, u8 *elementStorage, u32 unused, u32 cellIndex)
{
    s16 cellRectangle[4];
    MenuWidgetEntryGridCell *gridCell;
    s32 i;
    u32 elementVisible;
    u32 cellInView = 1;
    u32 textureRectIndex;
    volatile u32 paletteIndex;
    UiElement *imageElement;

    MenuWidget_GetIconGridCellRectangle(iconGrid, cellIndex, cellRectangle);
    if (cellRectangle[0] > iconGrid->visibleRight) {
        cellInView = 0;
    } else if (cellRectangle[2] < iconGrid->visibleLeft) {
        cellInView = 0;
    } else if (cellRectangle[1] > iconGrid->visibleBottom) {
        cellInView = 0;
    } else if (cellRectangle[3] < iconGrid->visibleTop) {
        cellInView = 0;
    }
    if (cellInView == 0) {
        return 0;
    }
    gridCell = &iconGrid->cells[cellIndex];
    i = 0;
    goto cond;
body:
    imageElement = UiElement_FindById(elementStorage, gMenuWidgetMaskedIconListElementIds[i]);
    elementVisible = (gridCell->neighborMask & (1 << i)) ? 1 : 0;
    if (iconGrid->inputFlags.iconsVisible == 0) {
        elementVisible = 0;
    }
    imageElement->visible = elementVisible;
    i++;
cond:
    if (i < 8) goto body;
    elementVisible = 1;
    switch (gridCell->displayCode) {
    case 11:
        elementVisible = 0;
        break;
    case 8:
        textureRectIndex = gridCell->hasAlternateGridMessage ? 0x1b : 0x16;
        paletteIndex = 4;
        break;
    case 4:
        textureRectIndex = gridCell->hasAlternateGridMessage ? 0x1c : 0x17;
        paletteIndex = 5;
        break;
    case 5:
        textureRectIndex = gridCell->hasAlternateGridMessage ? 0x1d : 0x18;
        paletteIndex = 6;
        break;
    case 3:
        textureRectIndex = gridCell->hasAlternateGridMessage ? 0x1a : 0x15;
        paletteIndex = 3;
        break;
    case 9:
        textureRectIndex = gridCell->hasAlternateGridMessage ? 0x1e : 0x19;
        paletteIndex = 7;
        break;
    default:
        elementVisible = 0;
        break;
    }
    if (iconGrid->inputFlags.iconsVisible == 0) {
        elementVisible = 0;
    }
    imageElement = UiElement_FindById(elementStorage, 0xb);
    imageElement->visible = elementVisible;
    if (elementVisible) {
        UiImage_SetTextureRectIndex(imageElement, textureRectIndex);
        UiImage_SetPaletteIndex(imageElement, paletteIndex);
    }
    elementVisible = gridCell->entryFlagSet ? 1 : 0;
    if (iconGrid->inputFlags.iconsVisible == 0) {
        elementVisible = 0;
    }
    imageElement = UiElement_FindById(elementStorage, 0xa);
    imageElement->visible = elementVisible;
    if (elementVisible) {
        UiImage_SetTextureRectIndex(imageElement, (u8)(gridCell->hasAlternateGridMessage ? 0x20 : 0x1f));
    }
    return 1;
}
