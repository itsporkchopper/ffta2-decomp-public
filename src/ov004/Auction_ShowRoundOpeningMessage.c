#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern s8 gAuctionSelectedAreaId;
extern s32 gAuctionTextToken28Value;
extern s32 gAuctionTextToken27Value;

extern void SaveData_GetByteVariable(int);
extern int Auction_GetAssignmentGroupIndex(void);
extern u8 *Auction_GetSavedState(void);
extern int Auction_GetAssignmentGroupFlagMaskOne(int);
extern void Text_SetPrimaryArgument(int);
extern void Text_SetSecondaryArgument(int);
extern int Auction_LoadItemIconAndGetBankIndex(void *, int);
extern void Auction_ShowMessageAndWaitForInput(void *, int);
extern void Auction_ReleaseItemIcon(int);

void Auction_ShowRoundOpeningMessage(void *a)
{
    int r;
    int h;
    u8 *q;
    int x;
    s8 *base;

    SaveData_GetByteVariable(0x16);
    r = Auction_GetAssignmentGroupIndex();
    x = *(s8 *)(gAuction.p + 0x973);
    gAuctionTextToken28Value = x;
    gAuctionTextToken27Value = *(s8 *)(gAuction.p + 0x972) + 1;
    q = Auction_GetSavedState();
    if (Auction_GetAssignmentGroupFlagMaskOne(r)) {
        h = *(u16 *)(q + gAuctionSelectedAreaId * 2 + 0x2c);
        Text_SetPrimaryArgument(h);
        Text_SetSecondaryArgument(1);
        r = Auction_LoadItemIconAndGetBankIndex(a, h);
        Auction_ShowMessageAndWaitForInput(a, 0xabf7);
        Auction_ReleaseItemIcon(r);
    } else {
        Auction_ShowMessageAndWaitForInput(a, 0xabf8);
    }
}
