#include "auction_sub_state.h"

typedef struct {
    u32 placementMode;
    u16 verticalOffset;
    u16 pad6;
    u32 faceTextureEnabled;
    u32 revealDelayMode;
    u8 requestedWidth;
    u8 pad11[3];
    u32 textAdvanceInputSuppressed : 1;
} Req;
#include "save_data.h"
extern AuctionSubState *gAuctionSub;
extern SaveAuctionState *Auction_GetSavedState(void);
extern void *UiObj_Create(u32, u32, void *, u32);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void Msg_CopyRecord(u16, void *);
extern s32 Obj_CreateSideSlidingMessageWindow(void *, void *);
extern s32 AuctionSub_HandleChargeAmountWindowMessage(void);
extern s32 AuctionSub_HandleItemPreviewMessage(void);
extern s32 AuctionSub_HandleAvailableBalanceWindowMessage(void);

s32 AuctionSub_PrepareInfoWindowsAndMessage(s32 unused, s32 messageId, s32 revealDelayMode)
{
    u8 messageRecord[0x10];
    Req windowParameters;

    Auction_GetSavedState();
    if (gAuctionSub->chargeAmountWindow == 0) {
        gAuctionSub->chargeAmountWindow = UiObj_Create(0, 0x7c, AuctionSub_HandleChargeAmountWindowMessage, 0);
    }
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        gAuctionSub->itemPreviewWindow = UiObj_Create(0, 0x7c, AuctionSub_HandleItemPreviewMessage, 0);
    }
    if (gAuctionSub->availableBalanceWindow == 0) {
        gAuctionSub->availableBalanceWindow = UiObj_Create(0, 0x7c, AuctionSub_HandleAvailableBalanceWindowMessage, 0);
    }
    MI_CpuFill8(&windowParameters, 0, 0x18);
    windowParameters.revealDelayMode = 0;
    windowParameters.verticalOffset = 0x12;
    windowParameters.textAdvanceInputSuppressed = 1;
    windowParameters.placementMode = 1;
    windowParameters.faceTextureEnabled = 1;
    windowParameters.revealDelayMode = revealDelayMode ? 1 : 0;
    windowParameters.requestedWidth = 0xf8;
    Msg_CopyRecord(messageId, messageRecord);
    return Obj_CreateSideSlidingMessageWindow(&windowParameters, messageRecord);
}
