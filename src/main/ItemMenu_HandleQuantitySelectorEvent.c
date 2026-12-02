#pragma opt_propagation off
#include "ui_object.h"
typedef struct { u32 f0; u32 menuMode; } ItemMenuModeAccess;
extern struct { u32 f0; u32 layoutResource; ItemMenuModeAccess *listState; u32 fc; u32 f10; u32 f14; u32 quantitySelector; } gItemMenuControlStateStorage;
extern u8 gItemMenuQuantitySelectorIconTextureKeyStorage[];
typedef struct {
    UiObj base;
    u8 hitRectStorage[0x144];
    u8 selectorState;
    s8 quantity;
    u16 itemId;
} ItemMenuQuantityPanelAccess;
typedef struct { s32 x0, y0, x1, y1; } HitRectBounds;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, s32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern UiElement *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiText_SetMessage(void *textElement, u32 messageId, s32 c);
extern void *UiTexture_FindByName(void *textureName);
extern void UiImage_SetTexture(void *imageElement, void *texture);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *textureDestination, u32 itemId);
extern void UiImage_SetPaletteIndex(void *imageElement, u32 paletteIndex);
extern void UiImage_SetTextureRectIndex(void *imageElement, u32 textureRectIndex);
extern void HitRects_Init(void *hitRects);
extern void HitRects_Add(void *hitRects, HitRectBounds *bounds, s32 flags);
extern void UiNumber_SetValue(void *numberElement, s32 formatFlags, s32 value);
extern void UiObj_ShowTree(void *treeCursor);
extern void HitRects_Register(void *hitRects);
extern void HitRects_Unregister(void *hitRects);
extern s32 ItemMenu_GetBuyPrice(u32 itemId);
extern s32 ItemMenu_GetSellPrice(u32 itemId);
extern s32 Stub_ReturnZero(void *o, s32 a);

s32 ItemMenu_HandleQuantitySelectorEvent(ItemMenuQuantityPanelAccess *panel, s32 *message)
{
    switch (message[0]) {
    case 1: {
        UiLayoutHeader *layout;
        u32 layoutResource;
        void *iconElement;
        s32 panelX, panelY;
        UiElement *element, *spanEndElement;
        HitRectBounds hitRect;
        s32 x0, y0, x1, y1;
        s32 elementX, elementY, rectWidth, rectHeight, spanEndX, spanEndWidth;
        layoutResource = gItemMenuControlStateStorage.layoutResource;
        if (panel == 0) {
            layout = 0;
        } else {
            layout = UiElements_BuildFromLayout(&panel->base.elementStorage, layoutResource, 0x19, panel);
        }
        panel->itemId = message[1];
        panel->quantity = 1;
        UiObj_SetRect(panel, layout->originX, layout->originY, layout->width, layout->height);
        UiText_SetMessage(UiElement_FindById(&panel->base.elementStorage, 0x20), (u16)(panel->itemId + 0x2af8), 0);
        iconElement = UiElement_FindById(&panel->base.elementStorage, 0x22);
        UiImage_SetTexture(iconElement, UiTexture_FindByName(gItemMenuQuantitySelectorIconTextureKeyStorage));
        UiImage_SetPaletteIndex(iconElement, ItemIcon_CopyTextureAndGetPaletteIndex(0, panel->itemId));
        UiImage_SetTextureRectIndex(iconElement, message[2] & 0xff);
        HitRects_Init(panel->hitRectStorage);
        panelX = panel->base.x;
        panelY = panel->base.y;
        element = UiElement_FindById(&panel->base.elementStorage, 0xd);
        spanEndElement = UiElement_FindById(&panel->base.elementStorage, 0x13);
        elementX = element->x;
        spanEndX = spanEndElement->x;
        spanEndWidth = spanEndElement->widthBits;
        rectWidth = spanEndX + spanEndWidth - elementX;
        rectHeight = element->heightBits;
        elementY = element->y;
        x0 = panelX + elementX;
        y0 = panelY + elementY;
        x1 = x0 + rectWidth;
        y1 = y0 + rectHeight;
        hitRect.x0 = x0;
        hitRect.y0 = y0;
        hitRect.x1 = x1;
        hitRect.y1 = y1;
        HitRects_Add(panel->hitRectStorage, &hitRect, 8);
        element = UiElement_FindById(&panel->base.elementStorage, 0x1c);
        elementX = element->x;
        rectWidth = element->widthBits;
        rectHeight = element->heightBits;
        x0 = panelX + elementX;
        elementY = element->y;
        y0 = panelY + elementY;
        x1 = x0 + rectWidth;
        y1 = y0 + rectHeight;
        hitRect.x0 = x0;
        hitRect.y0 = y0;
        hitRect.x1 = x1;
        hitRect.y1 = y1;
        HitRects_Add(panel->hitRectStorage, &hitRect, 8);
        element = UiElement_FindById(&panel->base.elementStorage, 0x1d);
        rectWidth = element->widthBits;
        rectHeight = element->heightBits;
        elementX = element->x;
        elementY = element->y;
        x0 = panelX + elementX;
        y0 = panelY + elementY;
        x1 = x0 + rectWidth;
        y1 = y0 + rectHeight;
        hitRect.x0 = x0;
        hitRect.y0 = y0;
        hitRect.x1 = x1;
        hitRect.y1 = y1;
        HitRects_Add(panel->hitRectStorage, &hitRect, 8);
        UiNumber_SetValue(UiElement_FindById(&panel->base.elementStorage, 0x14), 0, 0);
        UiNumber_SetValue(UiElement_FindById(&panel->base.elementStorage, 9), 0, 0);
        UiNumber_SetValue(UiElement_FindById(&panel->base.elementStorage, 0xc), 0, 0);
        UiObj_ShowTree(panel);
        break;
    }
    case 5:
        HitRects_Register(panel->hitRectStorage);
        panel->selectorState = 1;
        break;
    case 8: {
        s32 unitPrice = 0;
        if (gItemMenuControlStateStorage.listState != 0) {
            if (gItemMenuControlStateStorage.listState->menuMode == 0) {
                unitPrice = ItemMenu_GetBuyPrice(panel->itemId);
            } else if (gItemMenuControlStateStorage.listState->menuMode == 1) {
                unitPrice = ItemMenu_GetSellPrice(panel->itemId);
            } else if (gItemMenuControlStateStorage.listState->menuMode == 2) {
                unitPrice = ItemMenu_GetBuyPrice(panel->itemId);
            }
        } else {
            unitPrice = ItemMenu_GetSellPrice(panel->itemId);
        }
        UiNumber_SetValue(UiElement_FindById(&panel->base.elementStorage, 0x14), 0, unitPrice);
        UiNumber_SetValue(UiElement_FindById(&panel->base.elementStorage, 9), 0, panel->quantity);
        UiNumber_SetValue(UiElement_FindById(&panel->base.elementStorage, 0xc), 0, panel->quantity * unitPrice);
        break;
    }
    case 4:
        HitRects_Unregister(panel->hitRectStorage);
        break;
    case 6:
        panel->selectorState = 2;
        break;
    case 2:
        gItemMenuControlStateStorage.quantitySelector = 0;
        break;
    default:
        return Stub_ReturnZero(panel, 0);
    }
    return 0;
}
