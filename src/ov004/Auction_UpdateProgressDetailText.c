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
extern AuctionProgressDetailSavedFlagsView *Auction_GetSavedState(void);
extern void *Msg_GetString(u16, s32, s32 *);
extern void UiText_SetString(void *, void *, s32);
extern void *Text_GetNextSegment(void *);

void Auction_UpdateProgressDetailText(AuctionProgressDetailWindowPrefixView *window)
{
    s32 detailMessageId = 0xac37;
    s32 selectedItemIndex;
    AuctionProgressDetailListSelectionPrefixView *listWidget = window->listWidget;
    AuctionProgressDetailSavedFlagsView *savedState;
    s32 out;
    void *textElements[3];
    s32 textElementIndex;
    void *textSegment;

    selectedItemIndex = (listWidget == 0) ? 0 : listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
    savedState = Auction_GetSavedState();
    switch (selectedItemIndex) {
    case 0: detailMessageId = savedState->b4 ? 0xac38 : 0xac3e; break;
    case 1: detailMessageId = savedState->b3 ? 0xac39 : 0xac3f; break;
    case 2: detailMessageId = savedState->b5 ? 0xac3a : 0xac40; break;
    case 3: detailMessageId = savedState->b6 ? 0xac3b : 0xac41; break;
    case 4: detailMessageId = savedState->b7 ? 0xac3c : 0xac42; break;
    case 5: detailMessageId = savedState->c0 ? 0xac3d : 0xac43; break;
    }
    textElements[0] = UiElement_FindById((u8 *)window + 0x24, 0x16);
    textElements[1] = UiElement_FindById((u8 *)window + 0x24, 0x17);
    textElements[2] = UiElement_FindById((u8 *)window + 0x24, 0x18);
    textSegment = Msg_GetString((u16)detailMessageId, 0, &out);
    textElementIndex = 0;
    goto cond;
body:
    UiText_SetString(textElements[textElementIndex], textSegment, out);
    if (textSegment != 0) {
        textSegment = Text_GetNextSegment(textSegment);
    }
    textElementIndex++;
cond:
    if (textElementIndex < 3) goto body;
}
