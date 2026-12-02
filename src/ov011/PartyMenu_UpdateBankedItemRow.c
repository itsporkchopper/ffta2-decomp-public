#include "ui_element.h"
#include "ui_list.h"
#pragma opt_lifetimes off

typedef struct {
    u8 *inventoryEntry;
    u32 itemNameTextAddress;
    u32 c;
    s32 candidateAllowed : 1;
    s32 reorderMarked : 1;
} PartyMenuBankedRowAccess;

typedef struct {
    PartyMenuBankedRowAccess rows[0x90];
    u8 rowOrder[0x90];
    u8 tail[8];
} PartyMenuBankedItemBank;

typedef struct {
    u8 pad[0x80];
    u8 iconPaletteIndex;
    u8 pad2[3];
    s32 iconUploadPending : 1;
} PartyMenuBankedIconSlotAccess;

typedef struct {
    s8 activeBankIndex;
    u8 pad[7];
    PartyMenuBankedItemBank banks[8];
    u8 pad2[0x4cc8 - 8 - 8 * 0x998];
    PartyMenuBankedIconSlotAccess iconSlots[1];
} PartyMenuBankedItemStateAccess;


typedef struct { u8 pad[0x7c]; u8 *listChild; u8 pad2[0x84 - 0x80]; u8 *context; u8 pad3[0x218 - 0x88]; PartyMenuBankedItemStateAccess *bankedItemState; } PartyMenuBankedListWindowAccess;

extern void UiList_UpdateSelectedRowMarker(void *, u32, u32);
extern UiElement *UiElement_FindById(void *, u32);
extern void UiText_SetString(void *, u32, u32);
extern u32 UiColor_Get(u32);
extern void UiText_SetColor(void *, u32);
extern void UiNumber_SetValue(void *, u32, s32);
extern void UiElement_SetDimmedWithChildren(void *, u32);
extern void UiImage_SetTexture(void *, u32);
extern void UiImage_QueueTextureUpload(void *, u32, void *, u32);
extern void UiImage_SetPaletteIndex(void *, u32);

s32 PartyMenu_UpdateBankedItemRow(PartyMenuBankedListWindowAccess *window, void *rowElementStorage, u32 unused, u32 rowIndex)
{
    UiElement *w;
    PartyMenuBankedItemStateAccess *st;
    PartyMenuBankedRowAccess *e;
    s32 firstVisibleIndex;

    st = window->bankedItemState;
    w = (UiElement *)&st->banks[st->activeBankIndex];
    e = &((PartyMenuBankedItemBank *)w)->rows[((PartyMenuBankedItemBank *)w)->rowOrder[rowIndex]];

    UiList_UpdateSelectedRowMarker(window->listChild, unused, rowIndex);
    w = UiElement_FindById(rowElementStorage, 0xb);
    UiText_SetString(w, e->itemNameTextAddress, 0);
    w->dimmed = (e->candidateAllowed == 0);
    if (e->reorderMarked) {
        UiText_SetColor(w, UiColor_Get(0x2b));
    } else {
        UiText_SetColor(w, UiColor_Get(0));
    }
    w = UiElement_FindById(rowElementStorage, 8);
    UiNumber_SetValue(w, 0, ((s8 *)e->inventoryEntry)[2]);
    UiElement_SetDimmedWithChildren(w, (u8)(e->candidateAllowed == 0));
    w = UiElement_FindById(rowElementStorage, 5);
    UiNumber_SetValue(w, 0, ((s8 *)e->inventoryEntry)[3]);
    UiElement_SetDimmedWithChildren(w, (u8)(e->candidateAllowed == 0));
    w = UiElement_FindById(rowElementStorage, 0xd);
    e = (PartyMenuBankedRowAccess *)window->listChild;
    if (e == 0) {
        firstVisibleIndex = 0;
    } else {
        firstVisibleIndex = ((UiList *)e)->columnCount * ((UiList *)e)->scrollRow
            + (((UiList *)e)->scrollColumn + ((UiList *)e)->cursorColumn);
    }
    st = (PartyMenuBankedItemStateAccess *)&st->iconSlots[rowIndex - firstVisibleIndex];
    if (((PartyMenuBankedIconSlotAccess *)st)->iconUploadPending) {
        UiImage_SetTexture(w, *(u32 *)(window->context + 0x80));
        UiImage_QueueTextureUpload(w, 0, st, 0x80);
        ((PartyMenuBankedIconSlotAccess *)st)->iconUploadPending = 0;
    }
    UiImage_SetPaletteIndex(w, ((PartyMenuBankedIconSlotAccess *)st)->iconPaletteIndex);
    return 1;
}
