#include "types.h"
#include "ui_list.h"

typedef struct { u8 pad[0x7c]; UiList *listChild; u8 pad2[0x218 - 0x80]; u8 *listState; } PartyMenuBankedWindowPrefixView;
typedef struct { s32 a; s32 messageCode; s32 rowIndex; } PartyMenuBankedSelectionMessageView;

extern void MapCursor_SetSuspended(s32);
extern void PartyMenu_EquipSelectedBankedItem(void *, void *);
extern void PartyMenu_SortInventoryAndRebuildBanks(void *);

s32 PartyMenu_ProcessBankedItemConfirmation(PartyMenuBankedWindowPrefixView *window, s32 flag)
{
    u8 *listState = window->listState;
    PartyMenuBankedSelectionMessageView selectionMessage;
    if (listState[3] == 0) {
        MapCursor_SetSuspended(0);
    }
    if (flag != 0) {
        return 0;
    }
    if (listState[3] == 0) {
        UiList *selectionList;
        s32 selectedRowIndex;
        selectionMessage.messageCode = 0x8001;
        selectionList = window->listChild;
        if (selectionList == 0) {
            selectedRowIndex = 0;
        } else {
            selectedRowIndex = selectionList->columnCount * (selectionList->scrollRow + selectionList->cursorRow)
                  + (selectionList->scrollColumn + selectionList->cursorColumn);
        }
        selectionMessage.rowIndex = selectedRowIndex;
        PartyMenu_EquipSelectedBankedItem(window, &selectionMessage);
    } else {
        PartyMenu_SortInventoryAndRebuildBanks(window);
        return 0;
    }
    return 1;
}
