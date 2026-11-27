#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*cb)(int); } A;

extern int Auction_GetBidderListCount(void);
extern void Auction_ApplyPendingBidderCountTransfers(void);
extern int _s32_div_f(int, int);
extern void Auction_SnapshotBidderSlotValues(void);
extern void Auction_ApplyBidderSlotCountTransfer(int, int);
extern void Auction_UpdateRankMatchedBidderRequests(int, void *);
extern void Auction_WriteBidderSlotTilemap(void);
extern void func_ov004_02133fb8(int);
extern void Auction_QueueMainTilemaps(void);
extern int Auction_HaveBidderSlotValuesChanged(void);
extern void Auction_PlaySound(int);
extern void Auction_ResetBidderSlotSelections(void);

#pragma opt_strength_reduction off
void Auction_RunBidderStepSequence(A *arg, int b)
{
    int h;
    int i;

    *(u32 *)(gAuction.p + 0x60) = 0;
    Auction_ApplyPendingBidderCountTransfers();
    *(u8 *)(gAuction.p + 0x96c) = 0;
    *(s8 *)(gAuction.p + 0x96d) = (s8)b;
    *(s8 *)(gAuction.p + 0x96e) = (s8)b;
    *(u8 *)(gAuction.p + 0x96f) = 1;
    b = *(s32 *)(gAuction.p + 0xcc) - *(s8 *)(gAuction.p + 0x96d);
    if (b == 0) b = 1;
    h = _s32_div_f(0xf0, b);
    arg->cb(4);
    do {
        Auction_SnapshotBidderSlotValues();
        arg->cb(h);
        i = 1;
        goto cond;
body:
        Auction_ApplyBidderSlotCountTransfer(i, (s8) * (u32 *)(gAuction.p + i * 4 + 0x68));
        i++;
cond:
        if (i < Auction_GetBidderListCount()) goto body;
        Auction_UpdateRankMatchedBidderRequests(*(s8 *)(gAuction.p + 0x96d), 0);
        Auction_WriteBidderSlotTilemap();
        func_ov004_02133fb8(1);
        Auction_QueueMainTilemaps();
        arg->cb(4);
        if (Auction_HaveBidderSlotValuesChanged()) Auction_PlaySound(0x8008);
        Auction_ResetBidderSlotSelections();
        *(s8 *)(gAuction.p + 0x96d) = *(s8 *)(gAuction.p + 0x96d) + 1;
        *(s8 *)(gAuction.p + 0x96e) = *(s8 *)(gAuction.p + 0x96e) + 1;
    } while (*(s8 *)(gAuction.p + 0x96d) < *(s32 *)(gAuction.p + 0xcc));
    *(u8 *)(gAuction.p + 0x96f) = 0;
    arg->cb(2);
}
