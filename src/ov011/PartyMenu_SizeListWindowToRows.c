#include "party_menu.h"

typedef struct {
    u8 pad0[0x88];
    void *text;
    u8 pad8c[0x94 - 0x8c];
} PartyMenuTextRowAccess;

typedef struct {
    void *text;
    u32 w;
} PartyMenuCompactTextRowAccess;

extern s32 Text_GetLineWidth(void *, s32);
extern UiElement *UiElement_FindById(UiElementStorage *elementStorage, u32 elementId);
extern s16 UiElement_GetLayoutRelativeX(UiElement *element);
extern u32 UiTextPanel_GetMinimumGroupY(u32 horizontalGroupIndex);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(void *, void *, s32, s32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void PartyMenu_SizeListWindowToRows(PartyMenuListWindow *self, s32 rowCount, s32 elementId, s32 compactRows) {
    s32 i;
    s32 rowWidth = 0x58;
    s32 k;
    s16 x;
    UiElement *layoutElement;
    UiElementStorage *layoutOwnerWords;
    u16 height;
    if (compactRows != 0) {
        rowWidth = 0x6c;
    }
    k = i = 0;
    goto cond;
body:
    {
        s32 textWidth;
        void *rowText;
        if (compactRows != 0) {
            rowText = ((PartyMenuCompactTextRowAccess *)self->rowStorage)[i].text;
        } else {
            rowText = ((PartyMenuTextRowAccess *)self->rowStorage)[i].text;
        }
        textWidth = Text_GetLineWidth(rowText, k);
        if (i == 5 && compactRows == 0) {
            textWidth = (s16)(textWidth - 0x10);
        }
        if (textWidth > rowWidth) {
            rowWidth = textWidth;
        }
        i++;
    }
cond:
    if (i < rowCount) goto body;
    rowWidth += 8;
    rowWidth = (s16)rowWidth;
    {
        UiList *list = self->listChild;
        if (list != 0) {
            list->scrollbarSideMode = 1;
            list->scrollbarXOffset = rowWidth;
        }
    }
    {
        UiObj *layoutChild = self->listChild ? self->listChild->renderObject : 0;
        layoutElement = UiElement_FindById(&layoutChild->elementStorage, elementId);
        layoutOwnerWords = layoutElement->storage;
    }
    {
        s32 elementRelativeX = UiElement_GetLayoutRelativeX(layoutElement);
        s32 layoutBaseX = layoutOwnerWords->layout->originX;
        s32 referenceX = self->base.elementStorage.layout->originX;
        height = self->base.heightBits;
        x = rowWidth + (s16)(layoutBaseX + elementRelativeX - referenceX);
    }
    {
        s32 bottomBoundary = UiTextPanel_GetMinimumGroupY(0);
        UiObj_SetRect(self, (s16)(0x100 - x), (s16)(bottomBoundary - height - 1), self->base.widthBits, height);
    }
    UiList_RebuildHitRects(self->listChild, self->hitRects, 0xffff, 0);
}
