#include "ui_object.h"

typedef struct { u32 messageId; } UiObjectMessageAccess;

typedef struct {
    u8 pad[0xa10];
    s32 categoryIndex;
    u8 pad2[0x10];
    u8 categoryDisabled[8];
} ItemMenuCategoryStateAccess;

typedef struct { u32 f0; u32 layoutResource; ItemMenuCategoryStateAccess *listState; } ItemMenuControlAccess;

typedef struct { s16 x; s16 y; } UiTransitionHalfwordPair;

typedef struct {
    UiObj base;
    u8 unk_7c[0x8];
    u8 panelStateBits;
    u8 pad2[3];
    UiElement *selectedCategoryElements[8];
    UiElement *otherCategoryElements[8];
    UiElement *categoryMessageElement;
    UiElement *fcc;
    UiElement *fd0;
    u8 hitRectStorage[0x218 - 0xd4];
    s32 buildHitRectsPending;
} ItemMenuCategoryPanelAccess;

typedef struct { UiTransitionHalfwordPair pairs[4]; } UiTransitionConfigCopy;
typedef struct { u8 refreshRequested : 1; } ItemMenuRefreshBitAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;
extern const UiTransitionConfigCopy gItemMenuCategoryPanelTransitionStorage;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(ItemMenuCategoryPanelAccess *, s32, s32, u32, u32);
extern UiElement *UiElement_FindById(void *, u32);
extern void HitRects_Init(void *);
extern void UiObj_ConfigureTransitions(ItemMenuCategoryPanelAccess *, UiTransitionConfigCopy *);
extern void UiObj_ShowTree(ItemMenuCategoryPanelAccess *);
extern void HitRects_SetEnabled(void *, u32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiText_SetMessage(UiElement *, u32, u32);
extern u16 UiElement_GetLayoutRelativeX(UiElement *);
extern void HitRects_Add(void *, s32 *, u32);
extern s32 Stub_ReturnZero(ItemMenuCategoryPanelAccess *, u32);

s32 ItemMenu_HandleCategoryPanelEvent(ItemMenuCategoryPanelAccess *self, UiObjectMessageAccess *msg)
{
    switch (msg->messageId) {
    case 1: {
        UiLayoutHeader *layout;
        UiTransitionConfigCopy transitions;
        u32 layoutResource = gItemMenuControlStateStorage.layoutResource;
        if (self == 0) {
            layout = 0;
        } else {
            layout = UiElements_BuildFromLayout(&self->base.elementStorage, layoutResource, 2, self);
        }
        UiObj_SetRect(self, layout->originX, layout->originY, layout->width, layout->height);
        self->selectedCategoryElements[0] = UiElement_FindById(&self->base.elementStorage, 0xf);
        self->otherCategoryElements[0] = UiElement_FindById(&self->base.elementStorage, 0x10);
        self->selectedCategoryElements[1] = UiElement_FindById(&self->base.elementStorage, 0x12);
        self->otherCategoryElements[1] = UiElement_FindById(&self->base.elementStorage, 0x13);
        self->selectedCategoryElements[2] = UiElement_FindById(&self->base.elementStorage, 0x15);
        self->otherCategoryElements[2] = UiElement_FindById(&self->base.elementStorage, 0x16);
        self->selectedCategoryElements[3] = UiElement_FindById(&self->base.elementStorage, 0x18);
        self->otherCategoryElements[3] = UiElement_FindById(&self->base.elementStorage, 0x19);
        self->selectedCategoryElements[4] = UiElement_FindById(&self->base.elementStorage, 0x1b);
        self->otherCategoryElements[4] = UiElement_FindById(&self->base.elementStorage, 0x1c);
        self->selectedCategoryElements[5] = UiElement_FindById(&self->base.elementStorage, 0x1e);
        self->otherCategoryElements[5] = UiElement_FindById(&self->base.elementStorage, 0x1f);
        self->selectedCategoryElements[6] = UiElement_FindById(&self->base.elementStorage, 0x21);
        self->otherCategoryElements[6] = UiElement_FindById(&self->base.elementStorage, 0x22);
        self->selectedCategoryElements[7] = UiElement_FindById(&self->base.elementStorage, 0x24);
        self->otherCategoryElements[7] = UiElement_FindById(&self->base.elementStorage, 0x25);
        self->categoryMessageElement = UiElement_FindById(&self->base.elementStorage, 0x26);
        self->fcc = UiElement_FindById(&self->base.elementStorage, 8);
        self->fd0 = UiElement_FindById(&self->base.elementStorage, 9);
        HitRects_Init(self->hitRectStorage);
        self->buildHitRectsPending = 1;
        transitions = gItemMenuCategoryPanelTransitionStorage;
        UiObj_ConfigureTransitions(self, &transitions);
        self->panelStateBits &= ~2;
        UiObj_ShowTree(self);
        break;
    }
    case 5:
        HitRects_SetEnabled(self->hitRectStorage, 1);
        HitRects_Register(self->hitRectStorage);
        self->panelStateBits |= 2;
        break;
    case 8: {
        s32 i;
        UiElement *selectedElement;
        UiElement *otherElement;
        u8 displayedCategoryCount;
        u8 availableCategoryCount;
        s32 hitRectBounds[4];
        if (((ItemMenuRefreshBitAccess *)&self->panelStateBits)->refreshRequested != 1) break;
        self->panelStateBits &= ~1;
        displayedCategoryCount = 0;
        i = 7;
        goto cond1;
    body1:
        {
            selectedElement = self->selectedCategoryElements[i];
            otherElement = self->otherCategoryElements[i];
            if (gItemMenuControlStateStorage.listState->categoryDisabled[i] == 1) {
                selectedElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
                otherElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
                goto next1;
            }
            if (i == gItemMenuControlStateStorage.listState->categoryIndex) {
                selectedElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
                otherElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
                UiText_SetMessage(self->categoryMessageElement, (u16)(i + 0x4656), 0);
            } else {
                selectedElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
                otherElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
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
                UiElement *categoryElement = self->selectedCategoryElements[i];
                hitRectBounds[0] = self->base.x + categoryElement->x;
                hitRectBounds[1] = self->base.y + categoryElement->y;
                hitRectBounds[2] = hitRectBounds[0] + categoryElement->widthBits;
                hitRectBounds[3] = hitRectBounds[1] + categoryElement->heightBits;
                HitRects_Add(self->hitRectStorage, hitRectBounds, 4);
            }
        }
        i++;
    cond2:
        if (i < 8) goto body2;
        self->buildHitRectsPending = 0;
        if (availableCategoryCount <= 1) {
            self->fcc->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
            self->fd0->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        } else {
            self->fcc->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
            self->fd0->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        }
        break;
    }
    case 4:
        HitRects_SetEnabled(self->hitRectStorage, 0);
        HitRects_Unregister(self->hitRectStorage);
        self->panelStateBits &= ~2;
        self->panelStateBits &= ~4;
        break;
    case 6:
        self->panelStateBits |= 4;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

const UiTransitionConfigCopy gItemMenuCategoryPanelTransitionStorage = { { { 15, 0 }, { -32, 0 }, { 6, 0 }, { -32, 0 } } };
