#include "auction_state.h"

extern AuctionControl gAuction;

#include "save_data.h"
extern SaveAuctionState *Auction_GetSavedState(void);
extern void Obj_ShowMessageAndWaitForClose(void *, int, int, int, int, int, int);
extern AuctionBlinkSprite *Auction_StartBlinkSprite(s16 firstMetadataIndex, s16 secondMetadataIndex, u8 drawAttribute);
extern void Auction_DeactivateBlinkSprite(u8 *spriteEntry);
extern void UiObj_SetVisible(u32, int);

void Auction_RunBlinkSpriteMessageSequence(void *task)
{
    AuctionBlinkSprite *firstBlinkSprite;
    AuctionBlinkSprite *secondBlinkSprite;

    if (((u32)Auction_GetSavedState()->flagBytes[5] << 27) >> 31) return;
    Obj_ShowMessageAndWaitForClose(task, 0xac46, 0x20, 0, 0x10, 0, 1);
    firstBlinkSprite = Auction_StartBlinkSprite(0x20, 0x21, 0);
    Obj_ShowMessageAndWaitForClose(task, 0xac47, 0x20, 0, 0x20, 0, 1);
    Auction_DeactivateBlinkSprite((u8 *)firstBlinkSprite);
    secondBlinkSprite = Auction_StartBlinkSprite(0x22, 0x23, 0);
    Obj_ShowMessageAndWaitForClose(task, 0xac48, 0x20, 0, 0x20, 0, 1);
    Auction_DeactivateBlinkSprite((u8 *)secondBlinkSprite);
    UiObj_SetVisible(((u32)gAuction.runtime->blinkIndicatorWindowId), 1);
    Obj_ShowMessageAndWaitForClose(task, 0xac49, 0x20, 0, 0x20, 0, 1);
    UiObj_SetVisible(((u32)gAuction.runtime->blinkIndicatorWindowId), 0);
}
