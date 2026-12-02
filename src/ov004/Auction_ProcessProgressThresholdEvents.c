#include "auction_state.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct {
    s16 x;
    s16 pad;
    s32 p4;
    s32 p8;
    void (*yieldCallback)(s32);
} ProgressEventTaskContextView;

typedef struct {
    u8 pad[0x95c];
    u8 *lim;
} Gt;

#include "save_data.h"
extern AuctionControl gAuction;
extern struct { volatile u32 value; } gAuctionProgressEventMessageId;
extern struct { u32 value; } gAuctionThresholdLabelMessageId;
extern struct { u32 value; } gAuctionChargeAmountArgument;

extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 EventAudio_GetPlayer(s32);
extern void SndPlayer_FadeVolume(s32, s32, s32);
extern s32 EventAudio_StopPlayer(s32);
extern void EventAudio_UnloadPlayer(s32);
extern s32 EventAudio_LoadMidi(s32);
extern void EventAudio_SetPlayer(s32, s32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
extern void Text_SetPrimaryArgument(u32);
extern void SaveData_AdjustBoundedIntCounter(u32);
extern void Inventory_AdjustQuantity(u32, s32);
extern s32 SaveData_AdjustChargeAmountClamped(s32);
extern s32 Auction_LoadItemIconAndGetBankIndex(ProgressEventTaskContextView *, u32);
extern void SndPlayer_Start(s32, s32);
extern void Obj_ShowMessageAndWaitForClose(ProgressEventTaskContextView *, u32, s32, s32, s32, s32, s32);
extern void SndPlayer_Stop(s32);
extern void Auction_ReleaseItemIcon(s32);


void Auction_ProcessProgressThresholdEvents(ProgressEventTaskContextView *taskContext)
{
    s32 itemIconBankIndex;
    s32 hasActiveCounter = 0;
    s32 i;
    SaveAuctionState *savedState;
    u8 *progressCounterRow;
    u32 sndPlayer;
    u16 itemId;
    sndPlayer = hasActiveCounter;
    progressCounterRow = gAuction.runtime->progressCounterData;
    savedState = Auction_GetSavedState();

    i = 0;
    goto c1;
b1:
    if (gAuction.runtime->counterActive[i] != 0) {
        hasActiveCounter = 1;
        goto out1;
    }
    i++;
c1:
    if (i < 10) goto b1;
out1:
    if (hasActiveCounter) {
        s32 audioPlayer = EventAudio_GetPlayer(0);
        if (audioPlayer != 0) {
            SndPlayer_FadeVolume(audioPlayer, 0x1e, 0);
            taskContext->yieldCallback(0x1e);
w1:
            if (EventAudio_StopPlayer(0) == 0) {
                taskContext->yieldCallback(1);
                goto w1;
            }
        }
        EventAudio_UnloadPlayer(0);
        sndPlayer = EventAudio_LoadMidi(0x2f);
        EventAudio_SetPlayer(0, sndPlayer);
w2:
        if (SndPlayer_FinishArchiveLoad(sndPlayer) == 0) {
            taskContext->yieldCallback(1);
            goto w2;
        }
    }
    i = 0;
    goto c2;
b2:
    {
        AuctionRuntime *auctionState = gAuction.runtime;
        if (auctionState->counterActive[i] != 0) {
            u32 messageId;
            switch (i) {
            case 0: savedState->flagBytes[4] |= 0x2; break;
            case 1: savedState->flagBytes[4] |= 0x4; break;
            case 2: savedState->flagBytes[4] |= 0x8; break;
            case 3: savedState->flagBytes[4] |= 0x10; break;
            case 4: savedState->flagBytes[4] |= 0x20; break;
            case 5: savedState->flagBytes[4] |= 0x40; break;
            case 6: savedState->flagBytes[4] |= 0x80; break;
            case 7: savedState->flagBytes[5] = (savedState->flagBytes[5] & ~1) | 1; break;
            case 8: savedState->flagBytes[5] |= 0x2; break;
            case 9: savedState->flagBytes[5] |= 0x4; break;
            }
            itemId = 0;
            messageId = 0xac2f;
            switch (progressCounterRow[1]) {
            case 2:
                gAuction.runtime->detailPanelAvailable = 1;
                savedState->flagBytes[3] |= 0x8;
                gAuctionProgressEventMessageId.value = 0x1be2;
                break;
            case 3:
                gAuction.runtime->detailPanelAvailable = 1;
                savedState->flagBytes[3] |= 0x10;
                gAuctionProgressEventMessageId.value = 0x1be3;
                break;
            case 4:
                gAuction.runtime->detailPanelAvailable = 1;
                savedState->flagBytes[3] |= 0x20;
                gAuctionProgressEventMessageId.value = 0x1be4;
                break;
            case 5:
                gAuction.runtime->detailPanelAvailable = 1;
                savedState->flagBytes[3] |= 0x40;
                gAuctionProgressEventMessageId.value = 0x1be5;
                break;
            case 6:
                gAuction.runtime->detailPanelAvailable = 1;
                savedState->flagBytes[3] |= 0x80;
                gAuctionProgressEventMessageId.value = 0x1be6;
                break;
            case 7:
                gAuction.runtime->detailPanelAvailable = 1;
                savedState->flagBytes[4] = (savedState->flagBytes[4] & ~1) | 1;
                gAuctionProgressEventMessageId.value = 0x1be7;
                break;
            case 9:
                Text_SetPrimaryArgument(*(u16 *)(progressCounterRow + 2));
                gAuctionProgressEventMessageId.value = 0x1be8;
                SaveData_AdjustBoundedIntCounter(*(u16 *)(progressCounterRow + 2));
                messageId = 0xac30;
                break;
            case 8:
                Text_SetPrimaryArgument(*(u16 *)(progressCounterRow + 2));
                gAuctionProgressEventMessageId.value = 0x1bea;
                Inventory_AdjustQuantity(*(u16 *)(progressCounterRow + 2), 1);
                itemId = *(u16 *)(progressCounterRow + 2);
                messageId = 0xac31;
                break;
            case 10: {
                u32 chargeAmount = *(u16 *)(progressCounterRow + 2);
                gAuctionChargeAmountArgument.value = chargeAmount;
                gAuctionProgressEventMessageId.value = 0x1be9;
                SaveData_AdjustChargeAmountClamped(chargeAmount);
                messageId = 0xac30;
                break;
            }
            }
            gAuctionThresholdLabelMessageId.value = i + 0x1bd8;
            itemIconBankIndex = Auction_LoadItemIconAndGetBankIndex(taskContext, itemId);
            if (sndPlayer != 0) {
                SndPlayer_FadeVolume(sndPlayer, 0, 0x64);
                SndPlayer_Start(sndPlayer, 0);
            }
            Obj_ShowMessageAndWaitForClose(taskContext, (u16)messageId, 0x40, 1, 0, 0, 0);
            if (sndPlayer != 0) {
                SndPlayer_FadeVolume(sndPlayer, 8, 0);
                taskContext->yieldCallback(8);
                SndPlayer_Stop(sndPlayer);
                taskContext->yieldCallback(0x10);
            }
            Auction_ReleaseItemIcon(itemIconBankIndex);
        }
    }
    i++;
    progressCounterRow += 4;
c2:
    if (i < 10) goto b2;
    if (hasActiveCounter == 0) return;
    {
        s32 audioPlayer = EventAudio_GetPlayer(0);
        if (audioPlayer != 0) {
            SndPlayer_FadeVolume(audioPlayer, 0x1e, 0);
            taskContext->yieldCallback(0x1e);
w3:
            if (EventAudio_StopPlayer(0) == 0) {
                taskContext->yieldCallback(1);
                goto w3;
            }
        }
        EventAudio_UnloadPlayer(0);
        sndPlayer = EventAudio_LoadMidi(0x29);
        EventAudio_SetPlayer(0, sndPlayer);
w4:
        if (SndPlayer_FinishArchiveLoad(sndPlayer) == 0) {
            taskContext->yieldCallback(1);
            goto w4;
        }
        SndPlayer_FadeVolume(sndPlayer, 0, 0x64);
        SndPlayer_Start(sndPlayer, 0);
    }
}
