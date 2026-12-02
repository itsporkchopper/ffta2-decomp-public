#include "auction_data.h"
#include "auction_sub_state.h"
#include "ui_list.h"

typedef struct { u8 pad[0x7c]; UiList *listWidget; } AuctionActionChoiceWindowView;
typedef struct { u8 b[4]; } T4;

extern AuctionSubState *gAuctionSub;
extern const u8 gAuctionFirstBidderSlotValue0[4];

extern u32 *UiElement_FindById(void *, u32);
extern void UiText_SetMessage(void *, u32, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern void UiNumber_SetValue(void *, u32, u32);
extern void UiElement_SetDimmedWithChildren(void *, u32);
extern void UiElements_SetListRowTextYOffset(void *, u32);

static inline s32 get_idx(AuctionActionChoiceWindowView *o)
{
    UiList *s = o->listWidget;
    if (s == 0) {
        return 0;
    }
    return s->columnCount * (s->scrollRow + s->cursorRow)
           + (s->scrollColumn + s->cursorColumn);
}

u32 AuctionSub_DrawActionChoiceRow(AuctionActionChoiceWindowView *window, void *rowElementStorage, u32 unused, s32 itemIndex)
{
    u32 *iconElement;
    BOOL isSelected;
    AuctionActionChoiceData *actionChoice;
    u8 bidderSlotValues[4];

    UiText_SetMessage(UiElement_FindById(rowElementStorage, 4), (u16)(itemIndex + 0x3e9b), 0);
    {
        s32 selectedItemIndex;
        UiList *listWidget = window->listWidget;
        if (listWidget != 0) { selectedItemIndex = listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn); } else { selectedItemIndex = 0; }
        if (selectedItemIndex != itemIndex) isSelected = 0; else isSelected = 1;
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById(rowElementStorage, 0), (u8)isSelected);
    iconElement = UiElement_FindById(rowElementStorage, 5);
    if (itemIndex >= 4) {
        iconElement[2] &= ~0x400000;
    } else {
        UiImage_SetTextureRectIndex(iconElement, (u8)(itemIndex + 8));
        iconElement[2] |= 0x400000;
    }
    if (itemIndex >= 0 && itemIndex <= 3) {
        actionChoice = Auction_GetActionChoiceData(0) + 1 + itemIndex;
        UiNumber_SetValue(UiElement_FindById(rowElementStorage, 6), 0, actionChoice->threshold);
        bidderSlotValues[0] = gAuctionFirstBidderSlotValue0[0];
        bidderSlotValues[1] = gAuctionFirstBidderSlotValue0[1];
        bidderSlotValues[2] = gAuctionFirstBidderSlotValue0[2];
        bidderSlotValues[3] = gAuctionFirstBidderSlotValue0[3];
        itemIndex = bidderSlotValues[itemIndex];
        if (actionChoice->threshold > gAuctionSub->availableBalance || itemIndex == actionChoice->bidderSlot) {
            UiElement_FindById(rowElementStorage, 4)[2] |= 0x8000000;
            UiElement_SetDimmedWithChildren(UiElement_FindById(rowElementStorage, 6), 1);
            UiElement_SetDimmedWithChildren(UiElement_FindById(rowElementStorage, 0xb), 1);
        } else {
            UiElement_FindById(rowElementStorage, 4)[2] &= ~0x8000000;
            UiElement_SetDimmedWithChildren(UiElement_FindById(rowElementStorage, 6), 0);
            UiElement_SetDimmedWithChildren(UiElement_FindById(rowElementStorage, 0xb), 0);
        }
        UiNumber_SetValue(UiElement_FindById(rowElementStorage, 0xb), 0, itemIndex);
    } else {
        void *q;
        UiElements_SetListRowTextYOffset(rowElementStorage, 0x10);
        UiElement_FindById(rowElementStorage, 4)[2] &= ~0x8000000;
        q = UiElement_FindById(rowElementStorage, 6);
        UiElement_SetVisibleWithChildren(q, 0);
        UiElement_SetDimmedWithChildren(q, 0);
        q = UiElement_FindById(rowElementStorage, 0xb);
        UiElement_SetVisibleWithChildren(q, 0);
        UiElement_SetDimmedWithChildren(q, 0);
    }
    return 1;
}
