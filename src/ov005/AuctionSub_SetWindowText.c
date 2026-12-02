#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void Obj_ClearWindowTextById(void *);
extern void Msg_CopyRecord(u16, void *);
extern void Obj_ExchangeMessageTextModeById(void *, s32);
extern void Obj_SetWindowTextById(void *, void *);

void AuctionSub_SetWindowText(u32 messageId, s32 revealDelayMode)
{
    u8 messageRecord[16];
    Obj_ClearWindowTextById(gAuctionSub->messageWindowId);
    Msg_CopyRecord(messageId, messageRecord);
    Obj_ExchangeMessageTextModeById(gAuctionSub->messageWindowId, revealDelayMode != 0 ? 1 : 0);
    Obj_SetWindowTextById(gAuctionSub->messageWindowId, messageRecord);
}
