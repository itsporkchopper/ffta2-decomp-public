#include "types.h"

typedef struct { u32 messageId; } UiObjectMessageAccess;

typedef struct {
    u8 pad[8];
    u32 f8;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} UiElementGeometryAccess;

typedef struct {
    u8 pad[0xa10];
    s32 categoryIndex;
    u8 pad2[0x10];
    u8 categoryDisabled[8];
} ItemMenuCategoryStateAccess;

typedef struct { u32 f0; u32 layoutResource; ItemMenuCategoryStateAccess *listState; } ItemMenuControlAccess;

typedef struct { s16 x; s16 y; } UiTransitionHalfwordPair;

typedef struct { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } UiLayoutBoundsAccess;

typedef struct {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad1[0x24 - 0x20];
    u8 f24[0x84 - 0x24];
    u8 f84;
    u8 pad2[3];
    UiElementGeometryAccess *selectedCategoryElements[8];
    UiElementGeometryAccess *otherCategoryElements[8];
    UiElementGeometryAccess *categoryMessageElement;
    UiElementGeometryAccess *fcc;
    UiElementGeometryAccess *fd0;
    u8 hitRectStorage[0x218 - 0xd4];
    s32 buildHitRectsPending;
} ItemMenuCategoryPanelAccess;

typedef struct { UiTransitionHalfwordPair pairs[4]; } UiTransitionConfigCopy;
typedef struct { u8 refreshRequested : 1; } ItemMenuRefreshBitAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;
extern const UiTransitionConfigCopy gItemMenuCategoryPanelTransitionStorage;
extern UiLayoutBoundsAccess *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(ItemMenuCategoryPanelAccess *, s32, s32, u32, u32);
extern UiElementGeometryAccess *UiElement_FindById(void *, u32);
extern void HitRects_Init(void *);
extern void UiObj_ConfigureTransitions(ItemMenuCategoryPanelAccess *, UiTransitionConfigCopy *);
extern void UiObj_ShowTree(ItemMenuCategoryPanelAccess *);
extern void HitRects_SetEnabled(void *, u32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiText_SetMessage(UiElementGeometryAccess *, u32, u32);
extern u16 UiElement_GetLayoutRelativeX(UiElementGeometryAccess *);
extern void HitRects_Add(void *, s32 *, u32);
extern s32 Stub_ReturnZero(ItemMenuCategoryPanelAccess *, u32);

s32 ItemMenu_HandleCategoryPanelEvent(ItemMenuCategoryPanelAccess *self, UiObjectMessageAccess *msg)
{
    switch (msg->messageId) {
    case 1: {
        UiLayoutBoundsAccess *layout;
        UiTransitionConfigCopy transitions;
        u32 layoutResource = gItemMenuControlStateStorage.layoutResource;
        if (self == 0) {
            layout = 0;
        } else {
            layout = UiElements_BuildFromLayout(self->f24, layoutResource, 2, self);
        }
        UiObj_SetRect(self, layout->x, layout->y, layout->width, layout->height);
        self->selectedCategoryElements[0] = UiElement_FindById(self->f24, 0xf);
        self->otherCategoryElements[0] = UiElement_FindById(self->f24, 0x10);
        self->selectedCategoryElements[1] = UiElement_FindById(self->f24, 0x12);
        self->otherCategoryElements[1] = UiElement_FindById(self->f24, 0x13);
        self->selectedCategoryElements[2] = UiElement_FindById(self->f24, 0x15);
        self->otherCategoryElements[2] = UiElement_FindById(self->f24, 0x16);
        self->selectedCategoryElements[3] = UiElement_FindById(self->f24, 0x18);
        self->otherCategoryElements[3] = UiElement_FindById(self->f24, 0x19);
        self->selectedCategoryElements[4] = UiElement_FindById(self->f24, 0x1b);
        self->otherCategoryElements[4] = UiElement_FindById(self->f24, 0x1c);
        self->selectedCategoryElements[5] = UiElement_FindById(self->f24, 0x1e);
        self->otherCategoryElements[5] = UiElement_FindById(self->f24, 0x1f);
        self->selectedCategoryElements[6] = UiElement_FindById(self->f24, 0x21);
        self->otherCategoryElements[6] = UiElement_FindById(self->f24, 0x22);
        self->selectedCategoryElements[7] = UiElement_FindById(self->f24, 0x24);
        self->otherCategoryElements[7] = UiElement_FindById(self->f24, 0x25);
        self->categoryMessageElement = UiElement_FindById(self->f24, 0x26);
        self->fcc = UiElement_FindById(self->f24, 8);
        self->fd0 = UiElement_FindById(self->f24, 9);
        HitRects_Init(self->hitRectStorage);
        self->buildHitRectsPending = 1;
        transitions = gItemMenuCategoryPanelTransitionStorage;
        UiObj_ConfigureTransitions(self, &transitions);
        self->f84 &= ~2;
        UiObj_ShowTree(self);
        break;
    }
    case 5:
        HitRects_SetEnabled(self->hitRectStorage, 1);
        HitRects_Register(self->hitRectStorage);
        self->f84 |= 2;
        break;
    case 8: {
        s32 i;
        UiElementGeometryAccess *selectedElement;
        UiElementGeometryAccess *otherElement;
        u8 displayedCategoryCount;
        u8 availableCategoryCount;
        s32 hitRectBounds[4];
        if (((ItemMenuRefreshBitAccess *)&self->f84)->refreshRequested != 1) break;
        self->f84 &= ~1;
        displayedCategoryCount = 0;
        i = 7;
        goto cond1;
    body1:
        {
            selectedElement = self->selectedCategoryElements[i];
            otherElement = self->otherCategoryElements[i];
            if (gItemMenuControlStateStorage.listState->categoryDisabled[i] == 1) {
                selectedElement->f8 &= ~0x400000;
                otherElement->f8 &= ~0x400000;
                goto next1;
            }
            if (i == gItemMenuControlStateStorage.listState->categoryIndex) {
                selectedElement->f8 |= 0x400000;
                otherElement->f8 &= ~0x400000;
                UiText_SetMessage(self->categoryMessageElement, (u16)(i + 0x4656), 0);
            } else {
                selectedElement->f8 &= ~0x400000;
                otherElement->f8 |= 0x400000;
            }
            selectedElement->x = UiElement_GetLayoutRelativeX(self->selectedCategoryElements[7 - displayedCategoryCount]);
            otherElement->x = UiElement_GetLayoutRelativeX(self->otherCategoryElements[7 - displayedCategoryCount]);
            displayedCategoryCount++;
        }
    next1:
        i--;
    cond1:
        if (i >= 0) goto body1;
        availableCategoryCount = 0;
        i = 0;
        goto cond2;
    body2:
        if (gItemMenuControlStateStorage.listState->categoryDisabled[i] == 0) {
            availableCategoryCount++;
            if (self->buildHitRectsPending != 0) {
                UiElementGeometryAccess *categoryElement = self->selectedCategoryElements[i];
                hitRectBounds[0] = self->x + categoryElement->x;
                hitRectBounds[1] = self->y + categoryElement->y;
                hitRectBounds[2] = hitRectBounds[0] + categoryElement->width;
                hitRectBounds[3] = hitRectBounds[1] + categoryElement->height;
                HitRects_Add(self->hitRectStorage, hitRectBounds, 4);
            }
        }
        i++;
    cond2:
        if (i < 8) goto body2;
        self->buildHitRectsPending = 0;
        if (availableCategoryCount <= 1) {
            self->fcc->f8 &= ~0x400000;
            self->fd0->f8 &= ~0x400000;
        } else {
            self->fcc->f8 |= 0x400000;
            self->fd0->f8 |= 0x400000;
        }
        break;
    }
    case 4:
        HitRects_SetEnabled(self->hitRectStorage, 0);
        HitRects_Unregister(self->hitRectStorage);
        self->f84 &= ~2;
        self->f84 &= ~4;
        break;
    case 6:
        self->f84 |= 4;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
