#include "types.h"
#include "save_data.h"
#include "ui_list.h"

typedef struct {
    u8 pad[0x7c];
    UiList *listWidget;
} AuctionProgressDetailWindowPrefixView;

extern void *UiElement_FindById(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern SaveAuctionState *Auction_GetSavedState(void);
extern void UiText_SetMessage(void *, u32, s32);

s32 Auction_DrawProgressDetailListItem(AuctionProgressDetailWindowPrefixView *window, void *rowElementStorage, s32 unused, s32 itemIndex)
{
    s32 labelMessageId = 0x3e99;
    s32 isSelected;
    s32 selectedItemIndex;
    UiList *listWidget = window->listWidget;
    SaveAuctionState *savedState;
    void *selectionElement;

    selectedItemIndex = (listWidget == 0) ? 0 : listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
    if (selectedItemIndex == itemIndex) {
        isSelected = 1;
    } else {
        isSelected = 0;
    }
    selectionElement = UiElement_FindById(rowElementStorage, 0);
    UiElement_SetVisibleWithChildren(selectionElement, isSelected);
    savedState = Auction_GetSavedState();
    switch (itemIndex) {
    case 0: if (((u32)savedState->flagBytes[3] << 27) >> 31) labelMessageId = 0x1be3; break;
    case 1: if (((u32)savedState->flagBytes[3] << 28) >> 31) labelMessageId = 0x1be2; break;
    case 2: if (((u32)savedState->flagBytes[3] << 26) >> 31) labelMessageId = 0x1be4; break;
    case 3: if (((u32)savedState->flagBytes[3] << 25) >> 31) labelMessageId = 0x1be5; break;
    case 4: if (((u32)savedState->flagBytes[3] << 24) >> 31) labelMessageId = 0x1be6; break;
    case 5: if ((u32)(savedState->flagBytes[4] << 31) >> 31) labelMessageId = 0x1be7; break;
    }
    UiText_SetMessage(UiElement_FindById(rowElementStorage, 5), (u16)labelMessageId, 0);
    return 1;
}
