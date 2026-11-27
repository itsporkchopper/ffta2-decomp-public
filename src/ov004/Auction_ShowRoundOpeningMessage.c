#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern s8 data_021318a6;
extern s32 gAuctionTextToken28Value;
extern s32 gAuctionTextToken27Value;

extern void SaveData_GetByteVariable(int);
extern int func_020e89b4(void);
extern u8 *func_020e89a0(void);
extern int func_020e8a70(int);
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
    r = func_020e89b4();
    x = *(s8 *)(gAuction.p + 0x973);
    gAuctionTextToken28Value = x;
    gAuctionTextToken27Value = *(s8 *)(gAuction.p + 0x972) + 1;
    q = func_020e89a0();
    if (func_020e8a70(r)) {
        h = *(u16 *)(q + data_021318a6 * 2 + 0x2c);
        Text_SetPrimaryArgument(h);
        Text_SetSecondaryArgument(1);
        r = Auction_LoadItemIconAndGetBankIndex(a, h);
        Auction_ShowMessageAndWaitForInput(a, 0xabf7);
        Auction_ReleaseItemIcon(r);
    } else {
        Auction_ShowMessageAndWaitForInput(a, 0xabf8);
    }
}
