#include "types.h"

typedef struct PartyMenuSizingListAccess PartyMenuSizingListAccess;
struct PartyMenuSizingListAccess {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    PartyMenuSizingListAccess *layoutChild;
    u8 pad80[0xae - 0x80];
    u16 hae;
    u8 padb0[0xc4 - 0xb0];
    u32 fl;
};

typedef struct {
    u8 pad0[0x88];
    void *text;
    u8 pad8c[0x94 - 0x8c];
} PartyMenuTextRowAccess;

typedef struct {
    void *text;
    u32 w;
} PartyMenuCompactTextRowAccess;

typedef struct {
    u8 pad0[0x20];
    u16 width;
    u16 height;
    s16 *p24;
    u8 pad28[0x7c - 0x28];
    PartyMenuSizingListAccess *listChild;
    u8 pad80[0x88 - 0x80];
    u8 x88[0x218 - 0x88];
    void *rowStorage;
} PartyMenuListSizingWindowAccess;

extern s32 Text_GetLineWidth(void *, s32);
extern u8 *UiElement_FindById(void *, s32);
extern s32 UiElement_GetLayoutRelativeX(void);
extern s32 UiTextPanel_GetMinimumGroupY(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(void *, void *, s32, s32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void PartyMenu_SizeListWindowToRows(PartyMenuListSizingWindowAccess *self, s32 n, s32 elementId, s32 compactRows) {
    s32 i;
    s32 rowWidth = 0x58;
    s32 k;
    s16 x;
    s32 *layoutOwnerWords;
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
    if (i < n) goto body;
    rowWidth += 8;
    rowWidth = (s16)rowWidth;
    {
        PartyMenuSizingListAccess *list = self->listChild;
        if (list != 0) {
            list->fl = (list->fl & ~3) | 1;
            list->hae = rowWidth;
        }
    }
    {
        PartyMenuSizingListAccess *layoutChild = self->listChild ? self->listChild->layoutChild : 0;
        layoutOwnerWords = *(s32 **)(UiElement_FindById(layoutChild->x24, elementId) + 4);
    }
    {
        s32 elementRelativeX = UiElement_GetLayoutRelativeX();
        s32 layoutBaseX = *(s16 *)(*(u8 **)layoutOwnerWords + 4);
        s32 referenceX = self->p24[2];
        height = self->height;
        x = rowWidth + (s16)(layoutBaseX + elementRelativeX - referenceX);
    }
    {
        s32 bottomBoundary = UiTextPanel_GetMinimumGroupY(0);
        UiObj_SetRect(self, (s16)(0x100 - x), (s16)(bottomBoundary - height - 1), self->width, height);
    }
    UiList_RebuildHitRects(self->listChild, self->x88, 0xffff, 0);
}
