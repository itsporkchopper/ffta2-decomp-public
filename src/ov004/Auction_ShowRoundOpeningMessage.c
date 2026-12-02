#include "auction_state.h"
#include "save_data.h"
extern AuctionControl gAuction;
extern s8 gAuctionSelectedAreaId;
extern s32 gAuctionTextToken28Value;
extern s32 gAuctionTextToken27Value;

extern u8 SaveData_GetByteVariable(int);
extern int Auction_GetAssignmentGroupIndex(u32 groupOrAssignmentSelector);
extern SaveAuctionState *Auction_GetSavedState(void);
extern int Auction_GetAssignmentGroupFlagMaskOne(int);
extern void Text_SetPrimaryArgument(int);
extern void Text_SetSecondaryArgument(int);
extern int Auction_LoadItemIconAndGetBankIndex(void *, int);
extern void Auction_ShowMessageAndWaitForInput(void *, int);
extern void Auction_ReleaseItemIcon(int);

void Auction_ShowRoundOpeningMessage(void *task)
{
    int r;
    int itemId;
    SaveAuctionState *savedState;
    int x;
    s8 *base;
    r = Auction_GetAssignmentGroupIndex(SaveData_GetByteVariable(0x16));
    x = gAuction.runtime->areaCount;
    gAuctionTextToken28Value = x;
    gAuctionTextToken27Value = gAuction.runtime->currentAreaIndex + 1;
    savedState = Auction_GetSavedState();
    if (Auction_GetAssignmentGroupFlagMaskOne(r)) {
        itemId = savedState->areaLotItemIds[gAuctionSelectedAreaId];
        Text_SetPrimaryArgument(itemId);
        Text_SetSecondaryArgument(1);
        r = Auction_LoadItemIconAndGetBankIndex(task, itemId);
        Auction_ShowMessageAndWaitForInput(task, 0xabf7);
        Auction_ReleaseItemIcon(r);
    } else {
        Auction_ShowMessageAndWaitForInput(task, 0xabf8);
    }
}
