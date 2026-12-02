#include "types.h"

#include "save_data.h"
#include "ui_list.h"
typedef struct AuctionFlagChoiceWindowView { u8 pad[0x7c]; UiList *listState; } AuctionFlagChoiceWindowView;
extern SaveAuctionState *Auction_GetSavedState(void);
extern void *UiElement_FindById(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern void UiText_SetMessage(void *, u16, s32);

s32 AuctionSub_DrawFlagChoiceRow(AuctionFlagChoiceWindowView *window, void *elementStorage, s32 unused, u32 rowIndex)
{
    UiList *listState = window->listState;
    u32 selectedRow;
    u32 isSelected;
    u32 messageId = 0x3e99;
    SaveAuctionState *savedState;
    if (listState == 0) {
        selectedRow = 0;
    } else {
        selectedRow = listState->columnCount * (listState->scrollRow + listState->cursorRow) + (listState->scrollColumn + listState->cursorColumn);
    }
    if (selectedRow == rowIndex) isSelected = 1;
    else isSelected = 0;
    UiElement_SetVisibleWithChildren(UiElement_FindById(elementStorage, 0), isSelected);
    savedState = Auction_GetSavedState();
    switch (rowIndex) {
    case 0:
        if (((u32)savedState->flagBytes[3] << 27) >> 31) messageId = 0x1be3;
        break;
    case 1:
        if (((u32)savedState->flagBytes[3] << 28) >> 31) messageId = 0x1be2;
        break;
    case 2:
        if (((u32)savedState->flagBytes[3] << 26) >> 31) messageId = 0x1be4;
        break;
    case 3:
        if (((u32)savedState->flagBytes[3] << 25) >> 31) messageId = 0x1be5;
        break;
    case 4:
        if (((u32)savedState->flagBytes[3] << 24) >> 31) messageId = 0x1be6;
        break;
    case 5:
        if ((u32)(savedState->flagBytes[4] << 31) >> 31) messageId = 0x1be7;
        break;
    }
    UiText_SetMessage(UiElement_FindById(elementStorage, 5), messageId, 0);
    return 1;
}
