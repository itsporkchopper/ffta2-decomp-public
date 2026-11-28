#include "types.h"

typedef struct {
    u8 pad[0x9e];
    s16 columnCount;
    s16 fa0;
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} AuctionProgressDetailListSelectionPrefixView;

typedef struct {
    u8 pad[0x9f];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 c0 : 1;
} AuctionProgressDetailSavedFlagsView;

typedef struct {
    u8 pad[0x7c];
    AuctionProgressDetailListSelectionPrefixView *listWidget;
} AuctionProgressDetailWindowPrefixView;

extern void *UiElement_FindById(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern AuctionProgressDetailSavedFlagsView *Auction_GetSavedState(void);
extern void UiText_SetMessage(void *, u32, s32);

s32 Auction_DrawProgressDetailListItem(AuctionProgressDetailWindowPrefixView *window, void *rowElementStorage, s32 unused, s32 itemIndex)
{
    s32 labelMessageId = 0x3e99;
    s32 isSelected;
    s32 selectedItemIndex;
    AuctionProgressDetailListSelectionPrefixView *listWidget = window->listWidget;
    AuctionProgressDetailSavedFlagsView *savedState;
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
    case 0: if (savedState->b4) labelMessageId = 0x1be3; break;
    case 1: if (savedState->b3) labelMessageId = 0x1be2; break;
    case 2: if (savedState->b5) labelMessageId = 0x1be4; break;
    case 3: if (savedState->b6) labelMessageId = 0x1be5; break;
    case 4: if (savedState->b7) labelMessageId = 0x1be6; break;
    case 5: if (savedState->c0) labelMessageId = 0x1be7; break;
    }
    UiText_SetMessage(UiElement_FindById(rowElementStorage, 5), (u16)labelMessageId, 0);
    return 1;
}
