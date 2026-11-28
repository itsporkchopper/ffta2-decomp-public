#include "types.h"

typedef struct PartyMenuEquipmentListRenderPrefixView PartyMenuEquipmentListRenderPrefixView;
struct PartyMenuEquipmentListRenderPrefixView {
    u8 pad0[0x24];
    u8 elementStorage[0x7c - 0x24];
    PartyMenuEquipmentListRenderPrefixView *rowRenderObject;
};

typedef struct {
    u8 pad0[0x66];
    u16 changedEquipmentSlotMask;
} PartyMenuEquipmentChangeEntryPrefixView;

typedef struct {
    u8 pad0[0x6c];
    PartyMenuEquipmentChangeEntryPrefixView *selectedEntryRecord;
    u8 pad70[0x5ec - 0x70];
    u16 viewCode;
} PartyMenuEquipmentRowsContextPrefixView;

typedef struct {
    u8 pad0[0x80];
    u8 iconPaletteIndex : 8;
    u8 pad81[3];
    u32 iconUploadPending : 1;
    u32 pad84 : 31;
    void *labelText;
    u16 itemId;
    u16 h8e;
    u32 dimmed : 1;
    u32 pad90 : 31;
} PartyMenuEquipmentSlotRowView;

typedef struct {
    u8 pad0[0x7c];
    PartyMenuEquipmentListRenderPrefixView *listWidget;
    u8 pad80[0x84 - 0x80];
    PartyMenuEquipmentRowsContextPrefixView *menuContext;
    u8 pad88[0x218 - 0x88];
    PartyMenuEquipmentSlotRowView *rows;
    s32 pad21c : 11;
    s32 skipListResize : 1;
} PartyMenuEquipmentRowsWindowPrefixView;

extern void *PartyMenu_GetSelectedEntry(PartyMenuEquipmentRowsWindowPrefixView *);
extern u16 *Unit_GetProperty(void *, s32);
extern void *Msg_GetString(s32, s32, s32);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *, u16);
extern void UiElements_ClearTextUploadMarks(void *);
extern void PartyMenu_SizeListWindowToRows(PartyMenuEquipmentRowsWindowPrefixView *, s32, s32, s32);

#pragma opt_lifetimes off
s32 PartyMenu_BuildEquipmentSlotRows(PartyMenuEquipmentRowsWindowPrefixView *window) {
    PartyMenuEquipmentSlotRowView *row;
    u16 *equipmentItems;
    s32 slotIndex;
    s32 visibleRowCount;
    s32 specialRowMessageId;
    equipmentItems = Unit_GetProperty(PartyMenu_GetSelectedEntry(window), 0x25);
    row = window->rows;
    if (window->menuContext->viewCode == 0x14 || window->menuContext->viewCode == 3) {
        visibleRowCount = 6;
    } else {
        visibleRowCount = 5;
    }
    slotIndex = 0;
    specialRowMessageId = 0x23c6;
    goto cond;
body:
    if (slotIndex == 5) {
        row->itemId = 0;
        if (window->menuContext->viewCode == 3) {
            row->labelText = Msg_GetString(specialRowMessageId + 0xf, 0, 0);
            row->h8e = 0x1c;
        } else {
            row->labelText = Msg_GetString(specialRowMessageId, 0, 0);
            row->h8e = 0x1c;
        }
    } else {
        row->itemId = equipmentItems[slotIndex];
        row->labelText = Msg_GetString((u16)(row->itemId + 0x2af8), 0, 0);
        row->h8e = slotIndex + 0x17;
        row->iconPaletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(row, row->itemId);
        row->iconUploadPending = 1;
    }
    slotIndex++;
    row++;
cond:
    if (slotIndex < 6) goto body;
    if (window->menuContext->viewCode == 0x14) {
        row = window->rows + 5;
        row->dimmed = 1;
    }
    slotIndex = 0;
    goto cond2;
body2:
    if (window->menuContext->selectedEntryRecord->changedEquipmentSlotMask & (1 << slotIndex)) {
        row->dimmed = 0;
    }
    slotIndex++;
cond2:
    if (slotIndex < 5) goto body2;
    if (window->listWidget != 0 && window->listWidget->rowRenderObject != 0) {
        UiElements_ClearTextUploadMarks(window->listWidget->rowRenderObject->elementStorage);
    }
    if (!window->skipListResize) {
        PartyMenu_SizeListWindowToRows(window, visibleRowCount, 5, 0);
    }
    return 0;
}
