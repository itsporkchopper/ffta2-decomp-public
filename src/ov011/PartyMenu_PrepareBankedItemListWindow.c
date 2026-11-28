#include "types.h"

typedef struct {
    u16 *inventoryEntry;
    u32 itemNameTextAddress;
    u32 w8;
    u32 wc;
} PartyMenuBankedInventoryRowView;

typedef struct {
    PartyMenuBankedInventoryRowView rows[0x90];
    u8 rowOrder[0x90];
    s16 rowCount;
    s16 h992;
    s16 firstVisibleIndex;
    s16 selectedIndex;
} PartyMenuBankedItemBank;

typedef struct {
    s8 activeBankIndex;
    s8 bankCount;
    u8 equipmentSlotIndex;
    u8 bankContentMode;
    u16 h4;
    s16 requestedTouchBankIndex;
    PartyMenuBankedItemBank banks[8];
} PartyMenuBankedItemStatePrefixView;

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
    u8 pada0[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} PartyMenuBankedListSelectionPrefixView;

typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
    u8 pad5ee[0x600 - 0x5ee];
    u16 returnViewCode;
    u8 pad602;
    u8 savedTaskState;
    u8 pad604[0x620 - 0x604];
    s32 pad620 : 12;
    s32 f12 : 1;
    s32 pad13 : 1;
    s32 f14 : 1;
} PartyMenuBankedItemContextPrefixView;

typedef struct {
    u8 pad0[8];
    u32 flagsAndWeights;
} PartyMenuBankedElementPrefixView;

typedef struct {
    u8 pad0[0x7c];
    PartyMenuBankedListSelectionPrefixView *listWidget;
    u8 pad80[4];
    PartyMenuBankedItemContextPrefixView *partyMenuContext;
    u8 pad88[0x214 - 0x88];
    s32 initialSelectedRowIndex;
    PartyMenuBankedItemStatePrefixView *bankedItemState;
    s32 pad21c_lo : 13;
    s32 f13 : 1;
    s32 f14 : 1;
    s32 f15 : 1;
    s32 f16 : 1;
    s32 f17 : 1;
} PartyMenuBankedListWindowPrefixView;

extern void PartyMenu_EnsureAndClearWindowStorage(PartyMenuBankedListWindowPrefixView *, s32);
extern PartyMenuBankedElementPrefixView *UiElement_FindById(void *, s32);
extern void PartyMenu_BuildBankedItemRows(PartyMenuBankedListWindowPrefixView *);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void PartyMenu_UpdateVisibleBankItemIcons(PartyMenuBankedListWindowPrefixView *);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_SetComparisonItem(u32);
extern void ItemInfo_ShowItemComparison(u32);
extern void ItemInfo_RequestUnitToItemViewTransition(u32);
extern void PartyMenu_ShowListMessagePanel(PartyMenuBankedListWindowPrefixView *, s32);
extern void PartyMenu_ShowBankedItemMessagePanel(PartyMenuBankedListWindowPrefixView *);

s32 PartyMenu_PrepareBankedItemListWindow(PartyMenuBankedListWindowPrefixView *window) {
    PartyMenuBankedItemStatePrefixView *bankedItemState;
    PartyMenuBankedItemBank *activeBank;
    PartyMenuBankedListSelectionPrefixView *listWidget;
    s32 selectedRowIndex;
    u16 *inventoryEntry;
    u32 selectedItemId;
    u16 viewCode;
    PartyMenu_EnsureAndClearWindowStorage(window, 0x510c);
    bankedItemState = window->bankedItemState;
    bankedItemState->requestedTouchBankIndex = -1;
    viewCode = window->partyMenuContext->viewCode;
    if (viewCode == 0xe) {
        window->partyMenuContext->returnViewCode = 3;
        bankedItemState->bankContentMode = 0;
        bankedItemState->bankCount = 8;
    } else {
        if (viewCode == 0x13) {
            window->partyMenuContext->returnViewCode = viewCode;
            window->partyMenuContext->savedTaskState = 0x37;
        }
        if (window->partyMenuContext->viewCode != 0x16) {
            bankedItemState->bankContentMode = 1;
        } else {
            PartyMenuBankedElementPrefixView *o;
            bankedItemState->bankContentMode = 2;
            o = UiElement_FindById((u8 *)window + 0x24, 0x12);
            o->flagsAndWeights |= 0x40000000;
        }
        bankedItemState->bankCount = 8;
    }
    window->f13 = 1;
    window->initialSelectedRowIndex = 0;
    window->f16 = 0;
    window->f15 = 0;
    bankedItemState->activeBankIndex = -1;
    PartyMenu_BuildBankedItemRows(window);
    bankedItemState = window->bankedItemState;
    activeBank = &bankedItemState->banks[bankedItemState->activeBankIndex];
    listWidget = window->listWidget; UiList_ConfigureGrid(listWidget, listWidget->columnCount, activeBank->rowCount == 0 ? 1 : activeBank->rowCount, 0);
    PartyMenu_UpdateVisibleBankItemIcons(window);
    listWidget = window->listWidget;
    if (listWidget != 0) {
        selectedRowIndex = listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
    } else {
        selectedRowIndex = 0;
    }
    inventoryEntry = activeBank->rows[activeBank->rowOrder[selectedRowIndex]].inventoryEntry;
    if (inventoryEntry != 0) {
        selectedItemId = *inventoryEntry;
    } else {
        selectedItemId = 0;
    }
    viewCode = window->partyMenuContext->viewCode;
    if (viewCode == 0xe) {
        if (ItemInfo_GetDetailView() == 2) {
            ItemInfo_SetComparisonItem(selectedItemId);
        } else {
            ItemInfo_ShowItemComparison(selectedItemId);
        }
    } else if (viewCode != 0x16) {
        if (!window->partyMenuContext->f12) {
            if (!window->partyMenuContext->f14) {
                window->f16 = 1;
                window->partyMenuContext->f14 = 1;
            }
            ItemInfo_RequestUnitToItemViewTransition(selectedItemId);
        }
    }
    window->partyMenuContext->f12 = 0;
    PartyMenu_ShowListMessagePanel(window, 0);
    if (!window->f17) {
        PartyMenu_ShowBankedItemMessagePanel(window);
    }
    return 0;
}
