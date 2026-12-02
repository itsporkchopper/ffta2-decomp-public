#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionTaskYieldView;

extern void Auction_ResetBidderSpriteStates(void);
extern int Auction_GetBidderListCount(void);
extern int UnitData_GetProperty(int, int, int);
extern AuctionSpriteContext *Auction_CreateSpriteContext(u32, u32);
extern void Auction_SetSpriteProjectedPosition(AuctionSpriteContext *, int, int, int);
extern void Auction_QueueSpriteAnimationCommand(AuctionSpriteContext *, int, int, int, int);
extern int Auction_IsSpriteCommandQueueEmpty(AuctionSpriteContext *);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void Auction_CreateBidderSpriteContexts(AuctionTaskYieldView *task, int i)
{
    int rb;
    int ra;
    int y;
    AuctionBidderSpriteState *spriteStates = gAuction.runtime->spriteStates;
    AuctionBidderSpriteState *spriteState;
    AuctionSpriteContext *context;

    Auction_ResetBidderSpriteStates();
    y = 0x90 - ((Auction_GetBidderListCount() - 1) * 0x30) / 2;
    i = 1;
    goto c1;
b1:
    spriteState = &spriteStates[i];
    spriteState->requestedAnimationId = spriteStates[i].currentAnimationId = 1;
    {
        int bidderId = gAuction.runtime->bidders[i].bidderId;
        if (bidderId == 0x20) {
            ra = UnitData_GetProperty(1, 0, 0x57);
            rb = UnitData_GetProperty(1, 0, 0x53);
        } else {
            rb = *(u8 *)(gAuction.runtime->bidderData + bidderId * 0x30 + 0x2d);
            ra = UnitData_GetProperty(0, rb, 0x58);
            rb = UnitData_GetProperty(0, rb, 0x55);
        }
    }
    context = Auction_CreateSpriteContext((u16)rb, (u16)ra);
    spriteStates[(u32)i].contextHandle = context;
    Auction_SetSpriteProjectedPosition(context, (s16)y, 0x94, -100);
    Auction_QueueSpriteAnimationCommand(context, spriteState->currentAnimationId, 2, 0, 1);
    y = (s32)((u32)y + 0x30u);
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    for (;;) {
        y = 1;
        i = 1;
        goto c2;
b2:
        if (Auction_IsSpriteCommandQueueEmpty(spriteStates[i].contextHandle) == 1) y++;
        i++;
c2:
        if (i < Auction_GetBidderListCount()) goto b2;
        if (y == Auction_GetBidderListCount()) return;
        task->yieldCallback(1);
    }
}
