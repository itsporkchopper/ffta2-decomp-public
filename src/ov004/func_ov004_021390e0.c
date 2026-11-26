#include "types.h"

extern void Auction_InitializeBidderSlots(void);
extern void func_ov004_0213cdc4(void);
extern void Auction_LoadRecordProgressThresholds(int);
extern void Auction_ResetBidderSchedulingState(void);
extern void Auction_CreateBidderSpriteContexts(int);
extern void func_ov004_02138cfc(int, int, int);
extern void Auction_WaitAndReleaseBidderSpriteContexts(int);
extern s8 data_021318a6;

void func_ov004_021390e0(int a, int b, int c)
{
    *(volatile u16 *)0x4000304 |= 0x8000;
    if (b == 0xac21) {
        Auction_InitializeBidderSlots();
        func_ov004_0213cdc4();
        Auction_LoadRecordProgressThresholds(data_021318a6);
    }
    Auction_ResetBidderSchedulingState();
    Auction_CreateBidderSpriteContexts(a);
    func_ov004_02138cfc(a, b, c);
    Auction_WaitAndReleaseBidderSpriteContexts(a);
    *(volatile u16 *)0x4000304 &= ~0x8000;
}
