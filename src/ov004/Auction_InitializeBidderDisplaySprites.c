#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionTaskYieldView;

extern int Auction_GetBidderListCount(void);
extern int UiObj_GetNominalPostElementZBase(u32);
extern int UnitData_GetProperty(int, int, int);
extern void Auction_ResetBidderSpriteStates(void);
extern AuctionSpriteContext *Auction_CreateSpriteContext(u16, u16);
extern void Auction_SetSpriteProjectedPosition(AuctionSpriteContext *, s16, s16, s16);
extern void Auction_SetSpritePolygonId(AuctionSpriteContext *, int);
extern void Auction_QueueSpriteAnimationCommand(AuctionSpriteContext *, int, int, int, int);
extern int Auction_IsSpriteCommandQueueEmpty(AuctionSpriteContext *);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_propagation off
void Auction_InitializeBidderDisplaySprites(AuctionTaskYieldView *task)
{
    int zBase;
    int a;
    int emptyQueueCount;
    int x;
    AuctionBidderSpriteState *spriteStates;
    int i;
    int bidderId;
    AuctionSpriteContext *context;

    spriteStates = gAuction.runtime->spriteStates;
    Auction_ResetBidderSpriteStates();
    zBase = UiObj_GetNominalPostElementZBase(((u32)gAuction.runtime->bidderDisplayWindowId));
    i = 0;
    goto c1;
b1:
    bidderId = gAuction.runtime->bidders[i].bidderId;
    if (bidderId == 0x20) {
        a = UnitData_GetProperty(1, 0, 0x57);
        x = UnitData_GetProperty(1, 0, 0x53);
    } else {
        x = *(u8 *)(gAuction.runtime->bidderData + bidderId * 0x30 + 0x2d);
        a = UnitData_GetProperty(0, x, 0x58);
        x = UnitData_GetProperty(0, x, 0x55);
    }
    context = Auction_CreateSpriteContext(x, a);
    a = i * 12;
    ((AuctionBidderSpriteState *)((u8 *)spriteStates + a))->contextHandle = context;
    Auction_SetSpriteProjectedPosition(context, (s16)(((u32)(i + 1) << 31 >> 28) + 10), (s16)(i * 0x1a + 0x22), (s16)(i * 200 + zBase));
    Auction_SetSpritePolygonId(context, i + 0x15);
    Auction_QueueSpriteAnimationCommand(context, ((AuctionBidderSpriteState *)((u8 *)spriteStates + a))->currentAnimationId, 2, 0, 1);
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    for (;;) {
        emptyQueueCount = 0;
        i = 0;
        goto c2;
b2:
        if (Auction_IsSpriteCommandQueueEmpty(spriteStates[i].contextHandle) == 1) emptyQueueCount++;
        i++;
c2:
        if (i < Auction_GetBidderListCount()) goto b2;
        if (emptyQueueCount == Auction_GetBidderListCount()) break;
        task->yieldCallback(1);
    }
}
