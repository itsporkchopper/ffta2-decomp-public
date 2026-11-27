#pragma opt_propagation off
#include "types.h"
typedef struct { u32 f0; u32 menuMode; } ItemMenuModeAccess;
extern struct { u32 f0; u32 layoutResource; ItemMenuModeAccess *listState; u32 fc; u32 f10; u32 f14; u32 quantitySelector; } gItemMenuControlStateStorage;
extern u8 gItemMenuQuantitySelectorIconTextureKeyStorage[];
typedef struct { u8 pad[0xc]; s16 x; s16 y; u16 width; u16 height; } UiElementGeometryAccess;
typedef struct { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } UiLayoutBoundsAccess;
typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad20[4];
    u8 f24[0x58];
    u8 hitRectStorage[0x144];
    u8 selectorState;
    s8 quantity;
    u16 itemId;
} ItemMenuQuantityPanelAccess;
typedef struct { s32 x0, y0, x1, y1; } HitRectBounds;
extern UiLayoutBoundsAccess *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern UiElementGeometryAccess *UiElement_FindById(void *a, s32 id);
extern void UiText_SetMessage(void *a, u32 b, s32 c);
extern void *UiTexture_FindByName(void *a);
extern void UiImage_SetTexture(void *a, void *b);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *a, u32 b);
extern void UiImage_SetPaletteIndex(void *a, u32 b);
extern void UiImage_SetTextureRectIndex(void *a, u32 b);
extern void HitRects_Init(void *a);
extern void HitRects_Add(void *a, HitRectBounds *r, s32 n);
extern void UiNumber_SetValue(void *a, s32 b, s32 c);
extern void UiObj_ShowTree(void *o);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern s32 ItemMenu_GetBuyPrice(u32 a);
extern s32 ItemMenu_GetSellPrice(u32 a);
extern s32 Stub_ReturnZero(void *o, s32 a);

s32 ItemMenu_HandleQuantitySelectorEvent(ItemMenuQuantityPanelAccess *panel, s32 *message)
{
    switch (message[0]) {
    case 1: {
        UiLayoutBoundsAccess *layout;
        u32 layoutResource;
        void *iconElement;
        s32 x, y;
        UiElementGeometryAccess *element, *spanEndElement;
        HitRectBounds hitRect;
        s32 x0, y0, x1, y1;
        s32 ax, ay, aw, ah, bx, bw;
        layoutResource = gItemMenuControlStateStorage.layoutResource;
        if (panel == 0) {
            layout = 0;
        } else {
            layout = UiElements_BuildFromLayout(panel->f24, layoutResource, 0x19, panel);
        }
        panel->itemId = message[1];
        panel->quantity = 1;
        UiObj_SetRect(panel, layout->x, layout->y, layout->width, layout->height);
        UiText_SetMessage(UiElement_FindById(panel->f24, 0x20), (u16)(panel->itemId + 0x2af8), 0);
        iconElement = UiElement_FindById(panel->f24, 0x22);
        UiImage_SetTexture(iconElement, UiTexture_FindByName(gItemMenuQuantitySelectorIconTextureKeyStorage));
        UiImage_SetPaletteIndex(iconElement, ItemIcon_CopyTextureAndGetPaletteIndex(0, panel->itemId));
        UiImage_SetTextureRectIndex(iconElement, message[2] & 0xff);
        HitRects_Init(panel->hitRectStorage);
        x = panel->x;
        y = panel->y;
        element = UiElement_FindById(panel->f24, 0xd);
        spanEndElement = UiElement_FindById(panel->f24, 0x13);
        ax = element->x;
        bx = spanEndElement->x;
        bw = spanEndElement->width;
        aw = bx + bw - ax;
        ah = element->height;
        ay = element->y;
        x0 = x + ax;
        y0 = y + ay;
        x1 = x0 + aw;
        y1 = y0 + ah;
        hitRect.x0 = x0;
        hitRect.y0 = y0;
        hitRect.x1 = x1;
        hitRect.y1 = y1;
        HitRects_Add(panel->hitRectStorage, &hitRect, 8);
        element = UiElement_FindById(panel->f24, 0x1c);
        ax = element->x;
        aw = element->width;
        ah = element->height;
        x0 = x + ax;
        ay = element->y;
        y0 = y + ay;
        x1 = x0 + aw;
        y1 = y0 + ah;
        hitRect.x0 = x0;
        hitRect.y0 = y0;
        hitRect.x1 = x1;
        hitRect.y1 = y1;
        HitRects_Add(panel->hitRectStorage, &hitRect, 8);
        element = UiElement_FindById(panel->f24, 0x1d);
        aw = element->width;
        ah = element->height;
        ax = element->x;
        ay = element->y;
        x0 = x + ax;
        y0 = y + ay;
        x1 = x0 + aw;
        y1 = y0 + ah;
        hitRect.x0 = x0;
        hitRect.y0 = y0;
        hitRect.x1 = x1;
        hitRect.y1 = y1;
        HitRects_Add(panel->hitRectStorage, &hitRect, 8);
        UiNumber_SetValue(UiElement_FindById(panel->f24, 0x14), 0, 0);
        UiNumber_SetValue(UiElement_FindById(panel->f24, 9), 0, 0);
        UiNumber_SetValue(UiElement_FindById(panel->f24, 0xc), 0, 0);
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
        UiNumber_SetValue(UiElement_FindById(panel->f24, 0x14), 0, unitPrice);
        UiNumber_SetValue(UiElement_FindById(panel->f24, 9), 0, panel->quantity);
        UiNumber_SetValue(UiElement_FindById(panel->f24, 0xc), 0, panel->quantity * unitPrice);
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
