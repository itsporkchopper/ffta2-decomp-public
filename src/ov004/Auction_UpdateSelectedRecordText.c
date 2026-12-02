#include "ui_object.h"
#pragma opt_lifetimes off
#include "save_data.h"
extern s8 gAuctionSelectedAreaId;
extern u32 Auction_GetAssignedBidder(u32 areaId);
extern u32 Auction_GetAssignmentGroupIndex(u32 areaId);
extern u32 Auction_GetAssignmentGroupFlagMaskOne(s32 assignmentGroupIndex);
extern SaveAuctionState *Auction_GetSavedState(void);
extern u8 *UiElement_FindById(void *, int);
extern void UiText_SetMessage(u8 *, u32, int);
extern void Msg_GetString(u32, u32 *, int);
extern void UiText_SetString(u8 *, u32, int);
extern u32 Text_GetNextSegment(u32);

void Auction_UpdateSelectedRecordText(u8 *window)
{
    u32 messageText;
    u32 r;
    u8 *h;
    u8 *h2;
    r = Auction_GetAssignedBidder(gAuctionSelectedAreaId);
    if (r == 0x20 || Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId)) != 0) {
        r = 0x32e8;
    } else {
        r = r + 0x32c8;
    }
    UiText_SetMessage(UiElement_FindById(&((UiObj *)window)->elementStorage, 1), (u16)r, 0);
    Auction_GetSavedState();
    r = Auction_GetAssignedBidder(gAuctionSelectedAreaId) + 0xd2f0;
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId)) != 0) r = 0xd310;
    Msg_GetString((u16)r, &messageText, 0);
    UiText_SetString(UiElement_FindById(&((UiObj *)window)->elementStorage, 4), messageText, 0);
    r = (u32)UiElement_FindById(&((UiObj *)window)->elementStorage, 5);
    if (messageText != 0) messageText = Text_GetNextSegment(messageText);
    UiText_SetString((u8 *)r, messageText, 0);
    r = (u32)UiElement_FindById(&((UiObj *)window)->elementStorage, 6);
    if (messageText != 0) messageText = Text_GetNextSegment(messageText);
    UiText_SetString((u8 *)r, messageText, 0);
}
