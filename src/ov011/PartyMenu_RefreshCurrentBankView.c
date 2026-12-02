#include "types.h"
#include "ui_list.h"

typedef struct {
    u16 *p;
    u32 w4;
    u32 w8;
    u32 wc;
} Item;

typedef struct {
    Item item[0x90];
    u8 idx[0x90];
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
    UiList *listChild;
    u8 pad80[0x1d0 - 0x80];
    void *bankTabsPanel;
    u8 pad1d4[0x218 - 0x1d4];
    PartyMenuBankedItemStateAccess *bankedItemState;
} PartyMenuBankedListWindowAccess;

extern void PartyMenu_LayoutBankTabs(void *, s32, s32);
extern void UiList_ConfigureGrid(void *, s32, s32, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern void PartyMenu_UpdateVisibleBankItemIcons(PartyMenuBankedListWindowAccess *);

void PartyMenu_RefreshCurrentBankView(PartyMenuBankedListWindowAccess *self) {
    PartyMenuBankedItemStateAccess *bankedItemState = self->bankedItemState;
    PartyMenuBankedItemBank *activeBank = &bankedItemState->banks[bankedItemState->activeBankIndex];
    UiList *listChild;
    PartyMenu_LayoutBankTabs(self->bankTabsPanel, bankedItemState->activeBankIndex, 0);
    listChild = self->listChild;
    UiList_ConfigureGrid(listChild, listChild->columnCount, activeBank->rowCount, 0);
    UiList_SetScrollAndSelection(self->listChild, activeBank->firstVisibleIndex, activeBank->selectedIndex, 1);
    PartyMenu_UpdateVisibleBankItemIcons(self);
}
