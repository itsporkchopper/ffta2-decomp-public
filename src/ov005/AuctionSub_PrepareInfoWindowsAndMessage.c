#include "types.h"

typedef struct {
    u32 f0;
    u16 h4;
    u16 pad6;
    u32 f8;
    u32 fc;
    u8 b10;
    u8 pad11[3];
    u32 f14 : 1;
} Req;

extern u8 *gAuctionSub;
extern u8 *Auction_GetSavedState(void);
extern void *UiObj_Create(u32, u32, void *, u32);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void Msg_CopyRecord(u16, void *);
extern void Obj_CreateSideSlidingMessageWindow(void *, void *);
extern s32 AuctionSub_HandleChargeAmountWindowMessage(void);
extern s32 AuctionSub_HandleItemPreviewMessage(void);
extern s32 AuctionSub_HandleAvailableBalanceWindowMessage(void);

void AuctionSub_PrepareInfoWindowsAndMessage(s32 unused, s32 a, s32 b)
{
    u8 buf[0x10];
    Req r;

    Auction_GetSavedState();
    if (*(u32 *)(gAuctionSub + 0x3c) == 0) {
        *(void **)(gAuctionSub + 0x3c) = UiObj_Create(0, 0x7c, AuctionSub_HandleChargeAmountWindowMessage, 0);
    }
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        *(void **)(gAuctionSub + 0x40) = UiObj_Create(0, 0x7c, AuctionSub_HandleItemPreviewMessage, 0);
    }
    if (*(u32 *)(gAuctionSub + 0x44) == 0) {
        *(void **)(gAuctionSub + 0x44) = UiObj_Create(0, 0x7c, AuctionSub_HandleAvailableBalanceWindowMessage, 0);
    }
    MI_CpuFill8(&r, 0, 0x18);
    r.fc = 0;
    r.h4 = 0x12;
    r.f14 = 1;
    r.f0 = 1;
    r.f8 = 1;
    r.fc = b ? 1 : 0;
    r.b10 = 0xf8;
    Msg_CopyRecord(a, buf);
    Obj_CreateSideSlidingMessageWindow(&r, buf);
}
