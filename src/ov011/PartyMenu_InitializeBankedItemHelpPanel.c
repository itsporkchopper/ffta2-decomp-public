#include "types.h"
#include "ui_list.h"

typedef struct {
    u16 *inventoryEntry;
    u32 b;
    u32 c;
    u32 d;
} PartyMenuBankedRowAccess;

typedef struct {
    PartyMenuBankedRowAccess rows[0x90];
    u8 rowOrder[0x90];
    u8 tail[8];
} PartyMenuBankedItemBank;

typedef struct {
    s8 activeBankIndex;
    u8 pad[7];
    PartyMenuBankedItemBank banks[8];
} PartyMenuBankedItemStateAccess;

typedef struct {
    void *textElements[4];
    u8 pad[0x50 - 0x10];
    u32 textStorage;
} PartyMenuBankedPanelResourceAccess;

typedef struct { u8 pad[0x7c]; UiList *listChild; u8 pad2[0x218 - 0x80]; PartyMenuBankedItemStateAccess *bankedItemState; } PartyMenuBankedListWindowAccess;

typedef struct {
    u8 pad[0x24];
    u8 elementStorage[0x1d4 - 0x24];
    PartyMenuBankedListWindowAccess *bankedItemListWindow;
    u8 pad2[0x218 - 0x1d8];
    PartyMenuBankedPanelResourceAccess *panelStorage;
} PartyMenuBankedItemHelpPanelAccess;

extern void PartyMenu_EnsureAndClearWindowStorage(void *, u32);
extern u32 Heap_AllocById(u32, u32);
extern u32 *UiElement_FindById(void *, u32);
extern s32 PartyMenu_GetEntryMode(void);
extern void PartyMenu_UpdateBankedItemHelp(void *, u32);

s32 PartyMenu_InitializeBankedItemHelpPanel(PartyMenuBankedItemHelpPanelAccess *bankedItemHelpPanel)
{
    PartyMenuBankedPanelResourceAccess *panelStorage;
    PartyMenuBankedItemStateAccess *bankedItemState;
    PartyMenuBankedItemBank *bank;
    PartyMenuBankedListWindowAccess *bankedItemListWindow;
    UiList *listChild;
    s32 selectedRowIndex;
    u16 *inventoryEntry;

    PartyMenu_EnsureAndClearWindowStorage(bankedItemHelpPanel, 0x54);
    panelStorage = bankedItemHelpPanel->panelStorage;
    panelStorage->textStorage = Heap_AllocById(1, 0x3200);
    panelStorage->textElements[0] = UiElement_FindById(bankedItemHelpPanel->elementStorage, 0xa);
    panelStorage->textElements[1] = UiElement_FindById(bankedItemHelpPanel->elementStorage, 0xb);
    panelStorage->textElements[2] = UiElement_FindById(bankedItemHelpPanel->elementStorage, 0xc);
    panelStorage->textElements[3] = UiElement_FindById(bankedItemHelpPanel->elementStorage, 0xd);
    if (PartyMenu_GetEntryMode() == 7) {
        u32 *element = UiElement_FindById(bankedItemHelpPanel->elementStorage, 0xe);
        element[2] |= 0x40000000;
    }
    bankedItemListWindow = bankedItemHelpPanel->bankedItemListWindow;
    bankedItemState = bankedItemListWindow->bankedItemState;
    bank = &bankedItemState->banks[bankedItemState->activeBankIndex];
    listChild = bankedItemListWindow->listChild;
    if (listChild == 0) {
        selectedRowIndex = 0;
    } else {
        selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow)
            + (listChild->scrollColumn + listChild->cursorColumn);
    }
    inventoryEntry = bank->rows[bank->rowOrder[selectedRowIndex]].inventoryEntry;
    PartyMenu_UpdateBankedItemHelp(bankedItemHelpPanel, inventoryEntry != 0 ? *inventoryEntry : 0);
    return 0;
}
