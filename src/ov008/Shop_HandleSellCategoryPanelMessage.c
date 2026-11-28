#include "types.h"

typedef struct { u32 p0; u32 p4; u32 lo : 22; u32 enabled : 1; u32 hi : 9; s16 xPosition; s16 yPosition; u16 width; u16 height; } ShopSellCategoryElementAccessView;
typedef struct { u16 v[8]; } ShopSellCategoryTransitionPresetCopy;
typedef struct { u8 pad[4]; s16 originX; s16 originY; u16 width; u16 height; } ShopSellCategoryLayoutBoundsView;
typedef struct { s32 bounds[4]; } ShopSellCategoryHitRect;

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad1[4];
    u8 sub24[0x88 - 0x24];
    ShopSellCategoryElementAccessView *selectedCategoryElements[8];
    ShopSellCategoryElementAccessView *unselectedCategoryElements[8];
    ShopSellCategoryElementAccessView *f_c8;
    ShopSellCategoryElementAccessView *f_cc;
    void *categoryNameElement;
    u8 hitRects[0x218 - 0xd4];
    u32 hitRectPopulationPending;
} ShopSellCategoryPanelAccessView;

extern const u16 gShopSellCategoryPanelTransitions[8];
extern u8 *gShop[];

extern u32 ItemMenu_GetSharedLayoutResource(void);
extern ShopSellCategoryLayoutBoundsView *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void HitRects_Init(void *hitRects);
extern void UiObj_ConfigureTransitions(void *object, void *transitionDescriptors);
extern void UiObj_ShowTree(void *object);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 c);
extern u16 UiElement_GetLayoutRelativeX(void *element);
extern void HitRects_Add(void *hitRects, void *bounds, u32 hitFlags);
extern void HitRects_SetEnabled(void *hitRects, u32 enabled);
extern void HitRects_Register(void *hitRects);
extern void HitRects_Unregister(void *hitRects);
extern u32 Stub_ReturnZero(void *a, u32 b);

#define SUB(m) ((void *)((u8 *)(m) + 0x24))

u32 Shop_HandleSellCategoryPanelMessage(ShopSellCategoryPanelAccessView *panel, u32 *message)
{
    switch (*message) {
    case 1: {
        ShopSellCategoryLayoutBoundsView *layoutBounds;
        ShopSellCategoryTransitionPresetCopy transitionPreset;
        u32 layoutResource = ItemMenu_GetSharedLayoutResource();
        if (panel == 0) {
            layoutBounds = 0;
        } else {
            layoutBounds = UiElements_BuildFromLayout(SUB(panel), layoutResource, 0xc, panel);
        }
        UiObj_SetRect(panel, layoutBounds->originX, layoutBounds->originY, layoutBounds->width, layoutBounds->height);
        panel->selectedCategoryElements[0] = UiElement_FindById(SUB(panel), 0xf);
        panel->unselectedCategoryElements[0] = UiElement_FindById(SUB(panel), 0x10);
        panel->selectedCategoryElements[1] = UiElement_FindById(SUB(panel), 0x12);
        panel->unselectedCategoryElements[1] = UiElement_FindById(SUB(panel), 0x13);
        panel->selectedCategoryElements[2] = UiElement_FindById(SUB(panel), 0x15);
        panel->unselectedCategoryElements[2] = UiElement_FindById(SUB(panel), 0x16);
        panel->selectedCategoryElements[3] = UiElement_FindById(SUB(panel), 0x18);
        panel->unselectedCategoryElements[3] = UiElement_FindById(SUB(panel), 0x19);
        panel->selectedCategoryElements[4] = UiElement_FindById(SUB(panel), 0x1b);
        panel->unselectedCategoryElements[4] = UiElement_FindById(SUB(panel), 0x1c);
        panel->selectedCategoryElements[5] = UiElement_FindById(SUB(panel), 0x1e);
        panel->unselectedCategoryElements[5] = UiElement_FindById(SUB(panel), 0x1f);
        panel->selectedCategoryElements[6] = UiElement_FindById(SUB(panel), 0x21);
        panel->unselectedCategoryElements[6] = UiElement_FindById(SUB(panel), 0x22);
        panel->selectedCategoryElements[7] = UiElement_FindById(SUB(panel), 0x24);
        panel->unselectedCategoryElements[7] = UiElement_FindById(SUB(panel), 0x25);
        panel->f_c8 = UiElement_FindById(SUB(panel), 8);
        panel->f_cc = UiElement_FindById(SUB(panel), 9);
        panel->categoryNameElement = UiElement_FindById(SUB(panel), 0x26);
        HitRects_Init(panel->hitRects);
        panel->hitRectPopulationPending = 1;
        transitionPreset = *(const ShopSellCategoryTransitionPresetCopy *)gShopSellCategoryPanelTransitions;
        UiObj_ConfigureTransitions(panel, &transitionPreset);
        UiObj_ShowTree(panel);
        break;
    }
    case 8: {
        s32 categoryIndex;
        ShopSellCategoryElementAccessView *selectedCategoryElement;
        ShopSellCategoryElementAccessView *unselectedCategoryElement;
        u32 positionedCategoryCount = 0;
        u32 layoutSlotIndex;
        categoryIndex = 7;
        goto c1;
b1:
        {
            selectedCategoryElement = panel->selectedCategoryElements[categoryIndex];
            unselectedCategoryElement = panel->unselectedCategoryElements[categoryIndex];
            if (gShop[1][0x1b0 + categoryIndex] == 1) {
                selectedCategoryElement->enabled = 0;
                unselectedCategoryElement->enabled = 0;
            } else {
                if (categoryIndex == gShop[1][0x19e]) {
                    selectedCategoryElement->enabled = 1;
                    unselectedCategoryElement->enabled = 0;
                    UiText_SetMessage(panel->categoryNameElement, (u16)(categoryIndex + 0x46b5), 0);
                } else {
                    selectedCategoryElement->enabled = 0;
                    unselectedCategoryElement->enabled = 1;
                }
                layoutSlotIndex = 7 - positionedCategoryCount;
                selectedCategoryElement->xPosition = UiElement_GetLayoutRelativeX(panel->selectedCategoryElements[layoutSlotIndex]);
                unselectedCategoryElement->xPosition = UiElement_GetLayoutRelativeX(panel->unselectedCategoryElements[layoutSlotIndex]);
                positionedCategoryCount = (u8)(positionedCategoryCount + 1);
            }
        }
        categoryIndex--;
c1:
        if (categoryIndex >= 0) goto b1;
        {
            u32 selectableCategoryCount = 0;
            ShopSellCategoryHitRect hitRect;
            categoryIndex = 0;
            goto c2;
b2:
            {
                if (gShop[1][0x1b0 + categoryIndex] == 0) {
                    selectableCategoryCount = (u8)(selectableCategoryCount + 1);
                    if (panel->hitRectPopulationPending != 0) {
                        ShopSellCategoryElementAccessView *hitElement = panel->selectedCategoryElements[categoryIndex];
                        hitRect.bounds[0] = panel->x + hitElement->xPosition;
                        hitRect.bounds[1] = panel->y + hitElement->yPosition;
                        hitRect.bounds[2] = hitRect.bounds[0] + hitElement->width;
                        hitRect.bounds[3] = hitRect.bounds[1] + hitElement->height;
                        HitRects_Add(panel->hitRects, &hitRect, 4);
                    }
                }
            }
            categoryIndex++;
c2:
            if (categoryIndex < 8) goto b2;
            panel->hitRectPopulationPending = 0;
            if (selectableCategoryCount <= 1) {
                panel->f_c8->enabled = 0;
                panel->f_cc->enabled = 0;
            } else {
                panel->f_c8->enabled = 1;
                panel->f_cc->enabled = 1;
            }
        }
        break;
    }
    case 5:
        HitRects_SetEnabled(panel->hitRects, 1);
        HitRects_Register(panel->hitRects);
        break;
    case 4:
        HitRects_SetEnabled(panel->hitRects, 0);
        HitRects_Unregister(panel->hitRects);
        break;
    default:
        return Stub_ReturnZero(panel, 0);
    }
    return 0;
}
