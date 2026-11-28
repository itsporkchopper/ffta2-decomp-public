#include "types.h"

typedef struct {
    u8 pad0[0xa];
    s16 layoutY;
    u8 padc[2];
    s16 layoutHeight;
} EquipmentComparisonElementDescriptorPrefixView;

typedef struct {
    EquipmentComparisonElementDescriptorPrefixView *descriptor;
    u8 pad4[0x8 - 0x4];
    u32 elementControlBits;
    u8 padc[2];
    u16 yPosition;
    u8 pad10[2];
    u16 heightPixels;
} EquipmentComparisonElementPrefixView;

typedef struct {
    u8 pad0[0x8c];
    u16 itemId;
    u8 pad8e[0x94 - 0x8e];
} EquipmentComparisonItemRowPrefixView;

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
    u8 pada0[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} EquipmentComparisonListCursorPrefixView;

typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
} EquipmentComparisonContextPrefixView;

typedef struct {
    u8 pad0[0xa];
    u16 heightPixels;
} EquipmentComparisonLayoutPrefixView;

typedef struct {
    u8 pad0[0x22];
    u16 heightPixels;
    u8 pad24[0x7c - 0x24];
    EquipmentComparisonListCursorPrefixView *listChild;
    EquipmentComparisonLayoutPrefixView *layoutHeader;
    EquipmentComparisonContextPrefixView *partyMenuContext;
    u8 pad88[0x204 - 0x88];
    s32 equipmentRowIndex;
    u8 pad208[0x214 - 0x208];
    s32 listSelectionIndex;
    EquipmentComparisonItemRowPrefixView *equipmentRows;
} EquipmentComparisonWindowPrefixView;

extern s32 PartyMenu_GetEntryMode(void);
extern void UiWindow_ShowComparisonNumber(s32, s32);
extern void UiWindow_GetOrCreateNumericWindowWithDefaults(s32);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void PartyMenu_ShowSharedMessagePanelIfNeeded(EquipmentComparisonWindowPrefixView *);
extern void PartyMenu_ShowMessagePanelForView(EquipmentComparisonWindowPrefixView *, s32, s32);
extern s32 PartyMenu_EnsureAndClearWindowStorage(EquipmentComparisonWindowPrefixView *, s32);
extern EquipmentComparisonElementPrefixView *UiElement_FindById(void *, s32);
extern void UiList_ConfigureMinimumRowsAndItemCount(void *, s32);
extern s32 PartyMenu_BuildEquipmentSlotRows(EquipmentComparisonWindowPrefixView *);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_ShowItemComparison(u16);
extern void ItemInfo_SetComparisonItem(u16);

#pragma opt_lifetimes off
s32 PartyMenu_PrepareEquipmentComparisonList(EquipmentComparisonWindowPrefixView *self) {
    EquipmentComparisonElementPrefixView *verticalPositionElements[3];
    EquipmentComparisonElementPrefixView *heightElements[3];
    s32 elementIndex;
    s32 selectedRowIndex;
    EquipmentComparisonItemRowPrefixView *selectedEquipmentRow;
    s32 detailView;
    if (PartyMenu_GetEntryMode() == 5) {
        UiWindow_ShowComparisonNumber(0, -0xe);
        UiWindow_GetOrCreateNumericWindowWithDefaults(0);
        UiTextPanel_SetGroupOffset(0, 0, -0x20);
    }
    PartyMenu_ShowSharedMessagePanelIfNeeded(self);
    PartyMenu_ShowMessagePanelForView(self, 3, 0x23c0);
    PartyMenu_ShowMessagePanelForView(self, 0x14, 0x23c0);
    PartyMenu_EnsureAndClearWindowStorage(self, 0x378);
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        EquipmentComparisonElementPrefixView *p = UiElement_FindById((u8 *)self + 0x24, 0xe);
        p->elementControlBits |= 0x40000000;
    }
    heightElements[0] = UiElement_FindById((u8 *)self + 0x24, 4);
    heightElements[1] = UiElement_FindById((u8 *)self + 0x24, 5);
    heightElements[2] = UiElement_FindById((u8 *)self + 0x24, 6);
    verticalPositionElements[0] = UiElement_FindById((u8 *)self + 0x24, 7);
    verticalPositionElements[1] = UiElement_FindById((u8 *)self + 0x24, 8);
    verticalPositionElements[2] = UiElement_FindById((u8 *)self + 0x24, 9);
    if (self->partyMenuContext->viewCode == 0x14 || self->partyMenuContext->viewCode == 3) {
        elementIndex = 0;
        goto c1;
    b1:
        {
            EquipmentComparisonElementPrefixView *expandedHeightElement = heightElements[elementIndex];
            elementIndex++;
            expandedHeightElement->heightPixels = expandedHeightElement->descriptor->layoutHeight + 0x13;
        }
    c1:
        if (elementIndex < 3) goto b1;
        elementIndex = 0;
        goto c2;
    b2:
        {
            EquipmentComparisonElementPrefixView *expandedPositionElement = verticalPositionElements[elementIndex];
            elementIndex++;
            expandedPositionElement->yPosition = expandedPositionElement->descriptor->layoutY + 0x13;
        }
    c2:
        if (elementIndex < 3) goto b2;
        self->heightPixels = self->layoutHeader->heightPixels + 0x13;
        UiList_ConfigureMinimumRowsAndItemCount(self->listChild, 6);
    } else {
        elementIndex = 0;
        goto c3;
    b3:
        {
            EquipmentComparisonElementPrefixView *baseHeightElement = heightElements[elementIndex];
            elementIndex++;
            baseHeightElement->heightPixels = baseHeightElement->descriptor->layoutHeight;
        }
    c3:
        if (elementIndex < 3) goto b3;
        elementIndex = 0;
        goto c4;
    b4:
        {
            EquipmentComparisonElementPrefixView *basePositionElement = verticalPositionElements[elementIndex];
            elementIndex++;
            basePositionElement->yPosition = basePositionElement->descriptor->layoutY;
        }
    c4:
        if (elementIndex < 3) goto b4;
        self->heightPixels = self->layoutHeader->heightPixels;
        UiList_ConfigureMinimumRowsAndItemCount(self->listChild, 5);
    }
    PartyMenu_BuildEquipmentSlotRows(self);
    if (self->equipmentRowIndex < 0) {
        self->equipmentRowIndex = 0;
    }
    self->listSelectionIndex = self->equipmentRowIndex;
    UiList_SetScrollAndSelection(self->listChild, 0, self->listSelectionIndex, 0);
    {
        EquipmentComparisonListCursorPrefixView *listChild = self->listChild;
        if (listChild == 0) {
            selectedRowIndex = 0;
        } else {
            selectedRowIndex = listChild->scrollColumn + listChild->cursorColumn + listChild->columnCount * (listChild->scrollRow + listChild->cursorRow);
        }
    }
    selectedEquipmentRow = &self->equipmentRows[selectedRowIndex];
    detailView = ItemInfo_GetDetailView();
    if (detailView != 2) {
        ItemInfo_ShowItemComparison(selectedEquipmentRow->itemId);
    } else if (detailView == 2) {
        ItemInfo_SetComparisonItem(selectedEquipmentRow->itemId);
    }
    return 0;
}
