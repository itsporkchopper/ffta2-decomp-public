#include "ui_object.h"
#include "save_data.h"
#include "ui_list.h"

typedef struct {
    u8 pad[0x7c];
    UiList *listWidget;
} AuctionProgressDetailWindowPrefixView;

extern void *UiElement_FindById(void *, s32);
extern SaveAuctionState *Auction_GetSavedState(void);
extern void *Msg_GetString(u16, s32, s32 *);
extern void UiText_SetString(void *, void *, s32);
extern void *Text_GetNextSegment(void *);

void Auction_UpdateProgressDetailText(AuctionProgressDetailWindowPrefixView *window)
{
    s32 detailMessageId = 0xac37;
    s32 selectedItemIndex;
    UiList *listWidget = window->listWidget;
    SaveAuctionState *savedState;
    s32 textAux;
    void *textElements[3];
    s32 textElementIndex;
    void *textSegment;

    selectedItemIndex = (listWidget == 0) ? 0 : listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
    savedState = Auction_GetSavedState();
    switch (selectedItemIndex) {
    case 0: detailMessageId = (((u32)savedState->flagBytes[3] << 27) >> 31) ? 0xac38 : 0xac3e; break;
    case 1: detailMessageId = (((u32)savedState->flagBytes[3] << 28) >> 31) ? 0xac39 : 0xac3f; break;
    case 2: detailMessageId = (((u32)savedState->flagBytes[3] << 26) >> 31) ? 0xac3a : 0xac40; break;
    case 3: detailMessageId = (((u32)savedState->flagBytes[3] << 25) >> 31) ? 0xac3b : 0xac41; break;
    case 4: detailMessageId = (((u32)savedState->flagBytes[3] << 24) >> 31) ? 0xac3c : 0xac42; break;
    case 5: detailMessageId = ((u32)(savedState->flagBytes[4] << 31) >> 31) ? 0xac3d : 0xac43; break;
    }
    textElements[0] = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x16);
    textElements[1] = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x17);
    textElements[2] = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x18);
    textSegment = Msg_GetString((u16)detailMessageId, 0, &textAux);
    textElementIndex = 0;
    goto cond;
body:
    UiText_SetString(textElements[textElementIndex], textSegment, textAux);
    if (textSegment != 0) {
        textSegment = Text_GetNextSegment(textSegment);
    }
    textElementIndex++;
cond:
    if (textElementIndex < 3) goto body;
}
