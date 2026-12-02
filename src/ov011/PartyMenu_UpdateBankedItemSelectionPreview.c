#include "ui_object.h"

typedef struct {
    u16 *inventoryEntry;
    u32 w4;
    u32 w8;
    s32 f0 : 1;
    s32 reorderMarked : 1;
} PartyMenuBankedRowAccess;

typedef struct {
    PartyMenuBankedRowAccess rows[0x90];
    u8 rowOrder[0x90];
    s16 rowCount;
    s16 reorderSourceEntryIndex;
    s16 firstVisibleIndex;
    s16 selectedIndex;
} PartyMenuBankedItemBank;

typedef struct {
    s8 activeBankIndex;
    s8 n;
    u8 equipmentSlotIndex;
    u8 b3;
    u16 h4;
    s16 h6;
    PartyMenuBankedItemBank banks[8];
} PartyMenuBankedItemStateAccess;

typedef struct {
    u8 pad0[0x7c];
    u8 *rowRenderObject;
} PartyMenuListChildAccess;

typedef struct {
    u8 pad0[0x7c];
    PartyMenuListChildAccess *listChild;
    u8 pad80[0x1cc - 0x80];
    void *bankedItemHelpPanel;
    u8 pad1d0[0x218 - 0x1d0];
    PartyMenuBankedItemStateAccess *bankedItemState;
} PartyMenuBankedListWindowAccess;

typedef struct {
    u32 w0;
    u32 w4;
    s32 rowIndex;
} PartyMenuBankedSelectionEvent;

extern void *PartyMenu_GetSelectedEntry(PartyMenuBankedListWindowAccess *);
extern void UiElements_ClearTextUploadMarks(void *);
extern void PartyMenu_UpdateBankedItemHelp(void *, u32);
extern void ItemInfo_SetComparisonItem(u32);
extern void PartyMenu_PreviewEquipmentSelection(PartyMenuBankedListWindowAccess *, u32);
extern void PartyMenu_UpdateVisibleBankItemIcons(PartyMenuBankedListWindowAccess *);

#pragma opt_lifetimes off
s32 PartyMenu_UpdateBankedItemSelectionPreview(PartyMenuBankedListWindowAccess *self, PartyMenuBankedSelectionEvent *selectionEvent) {
    u32 selectedItemId;
    PartyMenuBankedItemBank *activeBank;
    s32 i;
    s32 k;
    u16 *inventoryEntry;
    PartyMenu_GetSelectedEntry(self);
    selectedItemId = 0;
    activeBank = &self->bankedItemState->banks[self->bankedItemState->activeBankIndex];
    if (activeBank->rows[activeBank->reorderSourceEntryIndex].reorderMarked) {
        activeBank->rowOrder[selectionEvent->rowIndex] = activeBank->reorderSourceEntryIndex;
        k = 0;
        i = 0;
        goto cond;
body:
        if (i == selectionEvent->rowIndex) {
            i++;
            goto cond;
        }
        if (k == activeBank->reorderSourceEntryIndex) {
            k++;
            goto cond;
        }
        activeBank->rowOrder[i] = k;
        i++;
        k++;
cond:
        if (i < activeBank->rowCount) goto body;
        if (self->listChild != 0 && self->listChild->rowRenderObject != 0) {
            UiElements_ClearTextUploadMarks(&((UiObj *)self->listChild->rowRenderObject)->elementStorage);
        }
    }
    inventoryEntry = activeBank->rows[activeBank->rowOrder[selectionEvent->rowIndex]].inventoryEntry;
    if (inventoryEntry != 0) {
        selectedItemId = *inventoryEntry;
    }
    PartyMenu_UpdateBankedItemHelp(self->bankedItemHelpPanel, selectedItemId);
    ItemInfo_SetComparisonItem(selectedItemId);
    PartyMenu_PreviewEquipmentSelection(self, selectedItemId);
    PartyMenu_UpdateVisibleBankItemIcons(self);
    return 0;
}
