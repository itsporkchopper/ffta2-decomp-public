#include "ui_object.h"
#include "save_data.h"
#include "ui_list.h"
typedef struct AuctionFlagChoiceWindowView { u8 pad[0x7c]; UiList *listState; } AuctionFlagChoiceWindowView;
extern SaveAuctionState *Auction_GetSavedState(void);
extern void *UiElement_FindById(void *, s32);
extern void *Msg_GetString(u16, s32, s32 *);
extern void UiText_SetString(void *, void *, s32);
extern void *Text_GetNextSegment(void *);

void AuctionSub_UpdateFlagChoiceHelpText(AuctionFlagChoiceWindowView *window)
{
    UiList *listState = window->listState;
    u32 selectedRow;
    u32 messageId = 0xac37;
    SaveAuctionState *savedState;
    void *textElements[3];
    s32 out;
    s32 i;
    void *encodedText;
    if (listState == 0) {
        selectedRow = 0;
    } else {
        selectedRow = listState->columnCount * (listState->scrollRow + listState->cursorRow) + (listState->scrollColumn + listState->cursorColumn);
    }
    savedState = Auction_GetSavedState();
    switch (selectedRow) {
    case 0:
        if (((u32)savedState->flagBytes[3] << 27) >> 31) messageId = 0xac38; else messageId = 0xac3e;
        break;
    case 1:
        if (((u32)savedState->flagBytes[3] << 28) >> 31) messageId = 0xac39; else messageId = 0xac3f;
        break;
    case 2:
        if (((u32)savedState->flagBytes[3] << 26) >> 31) messageId = 0xac3a; else messageId = 0xac40;
        break;
    case 3:
        if (((u32)savedState->flagBytes[3] << 25) >> 31) messageId = 0xac3b; else messageId = 0xac41;
        break;
    case 4:
        if (((u32)savedState->flagBytes[3] << 24) >> 31) messageId = 0xac3c; else messageId = 0xac42;
        break;
    case 5:
        if ((u32)(savedState->flagBytes[4] << 31) >> 31) messageId = 0xac3d; else messageId = 0xac43;
        break;
    }
    textElements[0] = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x16);
    textElements[1] = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x17);
    textElements[2] = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x18);
    encodedText = Msg_GetString(messageId, 0, &out);
    i = 0;
    goto c;
b:
    UiText_SetString(textElements[i], encodedText, out);
    if (encodedText != 0) encodedText = Text_GetNextSegment(encodedText);
    i++;
c:
    if (i < 3) goto b;
}
