#include "types.h"
#include "ui_list.h"

typedef struct {
    u8 pad[0x990];
    s16 h990;
    s16 cur;
    s16 firstVisibleIndex;
    s16 selectedIndex;
} Bank;

typedef struct {
    s8 activeBankIndex;
    u8 pad[7];
    Bank banks[8];
} PartyMenuBankedItemStatePrefixView;

typedef struct { u8 pad[0x7c]; UiList *listWidget; u8 pad2[0x218 - 0x80]; PartyMenuBankedItemStatePrefixView *bankedItemState; } PartyMenuBankWindowPrefixView;

s32 PartyMenu_SelectBank(PartyMenuBankWindowPrefixView *window, s32 newBankIndex)
{
    PartyMenuBankedItemStatePrefixView *bankedItemState = window->bankedItemState;
    s32 currentBankIndex = bankedItemState->activeBankIndex;
    Bank *currentBank;
    Bank *newBank;
    UiList *listWidget;
    s32 listPosition;
    if (newBankIndex != currentBankIndex) {
    currentBank = &bankedItemState->banks[currentBankIndex];
    listWidget = window->listWidget;
    if (listWidget == 0) {
        listPosition = 0;
    } else {
        listPosition = listWidget->columnCount * listWidget->scrollRow
            + (listWidget->scrollColumn + listWidget->cursorColumn);
    }
    currentBank->firstVisibleIndex = listPosition;
    listWidget = window->listWidget;
    if (listWidget == 0) {
        listPosition = 0;
    } else {
        listPosition = listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow)
            + (listWidget->scrollColumn + listWidget->cursorColumn);
    }
        currentBank->selectedIndex = listPosition;
    newBank = &bankedItemState->banks[newBankIndex];
    newBank->cur = 0;
    newBank->cur = 0;
    bankedItemState->activeBankIndex = newBankIndex;
    return 1;
    }
    return 0;
}
