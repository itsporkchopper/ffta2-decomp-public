#include "ui_object.h"
#include "ui_list.h"

typedef struct {
    u16 *inventoryEntry;
    u32 w4;
    u32 w8;
    u32 wc;
} PartyMenuBankedRowAccess;

typedef struct {
    PartyMenuBankedRowAccess rows[0x90];
    u8 rowOrder[0x90];
    s16 cnt;
    s16 reorderSourceEntryIndex;
    s16 firstVisibleIndex;
    s16 selectedIndex;
} PartyMenuBankedItemBank;

typedef struct {
    s8 activeBankIndex;
    s8 n;
    u8 b2;
    u8 b3;
    u16 rememberedSelectedItemId;
    u16 h6;
    PartyMenuBankedItemBank banks[8];
    u8 pad[0x440];
    u32 f17pad : 17;
    u32 restoreRememberedItemSelection : 1;
} PartyMenuBankedItemStateAccess;


typedef struct {
    u8 pad0[0x7c];
    UiList *listChild;
    u8 pad80[0x218 - 0x80];
    PartyMenuBankedItemStateAccess *bankedItemState;
} PartyMenuBankedListWindowAccess;

extern void Sound_PlayMenuHenseiEffect(s32);
extern void Inventory_SortItemEntryArrays(s32);
extern void PartyMenu_BuildBankedItemRows(PartyMenuBankedListWindowAccess *);
extern void PartyMenu_UpdateVisibleBankItemIcons(PartyMenuBankedListWindowAccess *);
extern void UiElements_ClearTextUploadMarks(void *);

void PartyMenu_SortInventoryAndRebuildBanks(PartyMenuBankedListWindowAccess *self) {
    PartyMenuBankedItemStateAccess *bankedItemState = self->bankedItemState;
    PartyMenuBankedItemBank *activeBank;
    UiList *listChild;
    s32 selectedRowIndex;
    u16 *inventoryEntry;
    Sound_PlayMenuHenseiEffect(3);
    bankedItemState->rememberedSelectedItemId = 0;
    activeBank = &self->bankedItemState->banks[self->bankedItemState->activeBankIndex];
    listChild = self->listChild;
    if (listChild != 0) {
        selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
    } else {
        selectedRowIndex = 0;
    }
    inventoryEntry = activeBank->rows[activeBank->rowOrder[selectedRowIndex]].inventoryEntry;
    if (inventoryEntry != 0) {
        bankedItemState->rememberedSelectedItemId = *inventoryEntry;
        bankedItemState->activeBankIndex = -1;
    }
    Inventory_SortItemEntryArrays(0);
    bankedItemState->restoreRememberedItemSelection = 1;
    PartyMenu_BuildBankedItemRows(self);
    bankedItemState->restoreRememberedItemSelection = 0;
    PartyMenu_UpdateVisibleBankItemIcons(self);
    if (self->listChild != 0 && self->listChild->renderObject != 0) {
        UiElements_ClearTextUploadMarks(&self->listChild->renderObject->elementStorage);
    }
}
