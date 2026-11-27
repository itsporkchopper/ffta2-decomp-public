#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern s8 gAuctionSelectedAreaId;
extern u16 gTextSubstitutionToken13MessageId;
extern u8 gAuctionBidderResultFlags[];
extern s32 gAuctionTextToken28Value;
extern s32 gAuctionTextToken27Value;

extern int Auction_GetBidderListCount(void);
extern u8 *Auction_GetSavedState(void);
extern int Auction_GetAssignedBidder(int);
extern int Auction_GetAssignmentGroupIndex(int);
extern int Auction_GetAssignmentGroupFlagMaskOne(int);
extern u32 Rand_NextU32(int);
extern void Text_SetPrimaryArgument(int);
extern void Text_SetSecondaryArgument(int);
extern void Auction_PlaySound(u16);
extern int Auction_LoadItemIconAndGetBankIndex(void *, int);
extern void Auction_ShowMessageAndWaitForClose(void *, int, int);
extern void Auction_ReleaseItemIcon(int);
extern void Auction_StoreRecordResultBidder(int, int);

#define P (gAuction.p)
#define B8(o) (*(s8 *)(P + (o)))
#define B16(o) (*(u16 *)(P + (o)))

void Auction_PresentAndStoreBidderResult(void *a, int b, int c)
{
    int cnt;
    int i;
    int h;
    int r;
    int v;
    u8 *q;
    u8 *p;
    int w;

    Auction_PlaySound(B8(0x924) == 0x20 ? 0x8016 : 0x8017);
    cnt = 0;
    i = 0;
    goto c1;
b1:
    if (*(s32 *)(P + 0x928) == *(s32 *)(P + 0x928 + i * 8)) cnt++;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    if (B8(0x924) == 0x20) {
        gTextSubstitutionToken13MessageId = 0x32e8;
        gAuctionBidderResultFlags[B8(0x972)] = 1;
    } else {
        gTextSubstitutionToken13MessageId = (u16)(B8(0x924) + 0x32c8);
        gAuctionBidderResultFlags[B8(0x972)] = 0;
    }
    i = 0;
    goto c2;
b2:
    if (B8(0x924) == *(s8 *)(P + i * 0x118 + 0x127)) goto d2;
    i++;
c2:
    if (i < Auction_GetBidderListCount()) goto b2;
d2:
    q = Auction_GetSavedState();
    h = *(u16 *)(q + gAuctionSelectedAreaId * 2 + 0x2c);
    Text_SetPrimaryArgument(h);
    Text_SetSecondaryArgument(1);
    r = Auction_LoadItemIconAndGetBankIndex(a, h);
    if (b) {
        p = P; v = *(u16 *)(p + 0x8d9e);
    } else if (c) {
        p = P; v = *(u16 *)(p + 0x8daa);
    } else if (cnt == 1) {
        p = P; v = *(u16 *)(p + 0x8d9e);
    } else {
        int t = B8(0x924);
        if (t == Auction_GetAssignedBidder(gAuctionSelectedAreaId) ||
            (t == 0x20 && Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId)))) {
            p = P; v = *(u16 *)(p + 0x8da2);
        } else {
            switch (Rand_NextU32(0) % 3) {
            case 0: p = P; v = *(u16 *)(p + 0x8da4); break;
            case 1: p = P; v = *(u16 *)(p + 0x8da6); break;
            default: p = P; v = *(u16 *)(p + 0x8da8); break;
            }
        }
    }
    gAuctionTextToken28Value = B8(0x973);
    gAuctionTextToken27Value = B8(0x972) + 1;
    if (b == 0) {
        *(u16 *)(p + i * 12 + 0xa12) = 0x19;
        w = 0x19;
        w -= 0x400;
    } else {
        w = 0x30;
    }
    Auction_ShowMessageAndWaitForClose(a, v, w);
    Auction_ReleaseItemIcon(r);
    Auction_StoreRecordResultBidder(gAuctionSelectedAreaId, B8(0x924));
    q[0xa1] |= 0x10;
}
