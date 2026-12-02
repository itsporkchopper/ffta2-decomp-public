#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "auction_data.h"
#include "auction_sub_state.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
typedef struct { u8 pad[8]; void *rowState; } RowSpriteTaskView;
#include "save_data.h"

extern AuctionSubState *gAuctionSub;
extern s8 gAuctionOutcomeSequencePending;
extern u8 gAuctionBidderResultFlags[];
extern SaveAuctionState *Auction_GetSavedState(void);
extern void AuctionSub_RebuildDetailDisplay(s32, s32, s32);
extern void *AuctionSub_PrepareInfoWindowsAndMessage(AuctionSubState *, s32, s32);
extern void AuctionSub_WaitWindowText(AuctionSubTaskView *);
extern void AuctionSub_WaitKeyOrTouch(AuctionSubTaskView *);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void Auction_SetAssignedBidder(s32, u32);
extern RowSpriteTaskView *Task_Create(s32, void *, s32, s32);
extern void AuctionSub_RunRowSpriteSequenceTask(void);
extern void AuctionSub_UpdateDetailRowHighlight(s32, s32);
extern void AuctionSub_CopyIndexedTransferBlock(s32);
extern s32 EventAudio_GetPlayer(s32);
extern void SndPlayer_FadeVolume(s32, s32, s32);
extern s32 EventAudio_StopPlayer(s32);
extern void EventAudio_UnloadPlayer(s32);
extern s32 EventAudio_LoadMidi(s32);
extern void EventAudio_SetPlayer(s32, s32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
extern void SndPlayer_Start(s32, s32);
extern void AuctionSub_SetWindowText(s32, s32);
extern void Text_SetPrimaryArgument(s32);
extern void Text_SetSecondaryArgument(s32);
extern s32 Text_LoadInlineItemIcon(u16, s32);
extern void Inventory_AdjustQuantity(u16, s32);
extern void Obj_ShowMessageAndWaitForClose(AuctionSubTaskView *, s32, s32, s32, s32, s32, s32);
extern void Text_ReleaseInlineItemIconResources(s32);
extern s32 SaveData_GetByteVariable(s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskTwo(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void SaveData_SetFlag(s32, s32);
extern s32 AuctionSub_CreateThreeChoiceWindow(s32);
extern s32 Obj_GetStateById(s32);

/* p8 and k are overwritten before use; their slots preserve allocation. */
s32 AuctionSub_RunPendingOutcomeSequence(AuctionSubTaskView *task, s32 initialChoice, SaveAuctionState *savedState, s32 transferBlockIndex)
{
    s32 rowSpriteState[2];
    u8 bidderId;
    s32 linkedAreaCount;
    s32 x10 = 0;
    s32 bidder0x20RowCount;
    s32 i, r4, r5;
    u8 *p;
    RowSpriteTaskView *createdTask;

    if (gAuctionOutcomeSequencePending == 0) return 0;
    gAuctionOutcomeSequencePending = 0;
    if (gAuctionSub->detailMode != 0) {
        gAuctionSub->detailMode = x10;
        AuctionSub_RebuildDetailDisplay(gAuctionSub->detailMode, 1, x10);
    }
    gAuctionSub->messageWindowId = AuctionSub_PrepareInfoWindowsAndMessage(gAuctionSub, 0xac24, 0);
    AuctionSub_WaitWindowText(task);
    AuctionSub_WaitKeyOrTouch(task);
    savedState = Auction_GetSavedState();
    bidder0x20RowCount = 0;
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne()) {
        i = 0;
        goto c1;
        b1:
        gAuctionSub->detailRowMarked[i] = 1;
        i++;
        c1:
        if (i < 5) goto b1;
    }
    i = 0;
    goto c2;
    b2:
    gAuctionSub->detailRowHighlighted[i] = 0;
    i++;
    c2:
    if (i < 5) goto b2;
    i = 0;
    goto unit_cond;
unit_body:
    {
        s32 lineupEntry = ((s8 (*)[5])savedState->groupLineupAreaIds)[gAuctionSub->assignmentGroupIndex][i];
        if (lineupEntry != 0) {
            bidderId = savedState->areaResultBidderIds[lineupEntry];
            Auction_SetAssignedBidder(lineupEntry, bidderId);
            rowSpriteState[0] = 0;
            rowSpriteState[1] = i;
            createdTask = Task_Create(6, AuctionSub_RunRowSpriteSequenceTask, 0x1000, *(s16 *)task);
            createdTask->rowState = rowSpriteState;
            AuctionSub_UpdateDetailRowHighlight(i, 1);
            transferBlockIndex = 0;
            for (;;) {
                AuctionSub_CopyIndexedTransferBlock(transferBlockIndex & 0xf);
                if (rowSpriteState[0] != 0) break;
                task->yieldCallback(1);
                if (rowSpriteState[0] != 0) break;
                task->yieldCallback(1);
                transferBlockIndex++;
                if (transferBlockIndex > 0xf) transferBlockIndex = 0xf;
            }
            AuctionSub_UpdateDetailRowHighlight(i, 0);
            gAuctionSub->detailRowMarked[i] = 0;
            AuctionSub_RebuildDetailDisplay(gAuctionSub->detailMode, 0, 1);
            gAuctionSub->detailRowHighlighted[i] = 1;
            if (bidderId == 0x20) bidder0x20RowCount++;
        }
    }
    i++;
unit_cond:
    if (i < 5) goto unit_body;
    p = (u8 *)Auction_GetAssignmentGroupData(gAuctionSub->assignmentGroupIndex);
    linkedAreaCount = 0;
    if (((AuctionAssignmentGroupData *)p)->linkedAreaIds[0] != 0) linkedAreaCount++;
    if (((AuctionAssignmentGroupData *)p)->linkedAreaIds[1] != 0) linkedAreaCount++;
    if (((AuctionAssignmentGroupData *)p)->linkedAreaIds[2] != 0) linkedAreaCount++;
    if (((AuctionAssignmentGroupData *)p)->linkedAreaIds[3] != 0) linkedAreaCount++;
    if (linkedAreaCount == bidder0x20RowCount) {
        SndPlayer_FadeVolume(EventAudio_GetPlayer(0), 0x1e, 0);
        task->yieldCallback(0x1e);
        w0: if (EventAudio_StopPlayer(0) == 0) { task->yieldCallback(1); goto w0; }
        EventAudio_UnloadPlayer(0);
        r4 = EventAudio_LoadMidi(0x25);
        EventAudio_SetPlayer(0, r4);
        w1: if (SndPlayer_FinishArchiveLoad(r4) == 0) { task->yieldCallback(1); goto w1; }
        SndPlayer_FadeVolume(r4, 0, 0x64);
        SndPlayer_Start(r4, 0);
        task->yieldCallback(0xf0);
        w2: if (EventAudio_StopPlayer(0) == 0) { task->yieldCallback(1); goto w2; }
        EventAudio_UnloadPlayer(0);
        r4 = EventAudio_LoadMidi(0x29);
        EventAudio_SetPlayer(0, r4);
        w3: if (SndPlayer_FinishArchiveLoad(r4) == 0) { task->yieldCallback(1); goto w3; }
        task->yieldCallback(0x1e);
        SndPlayer_FadeVolume(r4, 0, 0x64);
        SndPlayer_Start(r4, 0);
    } else {
        task->yieldCallback(0x3c);
    }
    i = 0;
    goto c3;
    b3:
    gAuctionSub->detailRowMarked[i] = 0;
    i++;
    c3:
    if (i < 5) goto b3;
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne()) {
        s32 resultFlagCount = 0;
        i = 0;
        goto reward_count_cond;
reward_count_body:
        if (gAuctionBidderResultFlags[i] != 0) resultFlagCount++;
        i++;
reward_count_cond:
        if (i < 4) goto reward_count_body;
        if (resultFlagCount == 0) {
            AuctionSub_SetWindowText(0xac26, 0);
            AuctionSub_WaitWindowText(task);
            AuctionSub_WaitKeyOrTouch(task);
        } else {
            s32 itemId;
            AuctionSub_SetWindowText(0xac34, 0);
            AuctionSub_WaitWindowText(task);
            AuctionSub_WaitKeyOrTouch(task);
            i = 0;
            goto reward_cond;
reward_body:
            if (gAuctionBidderResultFlags[i] != 0) {
                    itemId = savedState->areaLotItemIds[((s8 (*)[5])savedState->groupLineupAreaIds)[gAuctionSub->assignmentGroupIndex][i]];
                    Text_SetPrimaryArgument(itemId);
                    Text_SetSecondaryArgument(1);
                    goto reward_wait_cond;
reward_wait_body:
                    task->yieldCallback(1);
reward_wait_cond:
                    if (Text_LoadInlineItemIcon(itemId, 0) == 0) goto reward_wait_body;
                    Inventory_AdjustQuantity(itemId, 1);
                    Obj_ShowMessageAndWaitForClose(task, 0xac35, 0x58, 0, 0, 0, 0);
                    Text_ReleaseInlineItemIconResources(0);
            }
            i++;
reward_cond:
            if (i < 4) goto reward_body;
            if (linkedAreaCount == bidder0x20RowCount) {
                itemId = savedState->groupRewardItemIds[gAuctionSub->assignmentGroupIndex];
                Text_SetPrimaryArgument(itemId);
                goto bonus_wait_cond;
bonus_wait_body:
                task->yieldCallback(1);
bonus_wait_cond:
                if (Text_LoadInlineItemIcon(itemId, 0) == 0) goto bonus_wait_body;
                Inventory_AdjustQuantity(itemId, 1);
                Obj_ShowMessageAndWaitForClose(task, 0xac36, 0x58, 0, 0, 0, 0);
                Text_ReleaseInlineItemIconResources(0);
            }
        }
    } else {
        s32 messageId = 0xac26;
        if (bidder0x20RowCount != 0) {
            if (linkedAreaCount == bidder0x20RowCount) {
                if (!(((u32)savedState->flagBytes[3] << 27) >> 31)) {
                    messageId += 8;
                } else {
                    p = savedState->groupFlags;
                    messageId += 4;
                    x10 = 1;
                    p[gAuctionSub->assignmentGroupIndex] |= 2;
                }
            } else {
                if (bidder0x20RowCount == 1) messageId += 1;
                if (bidder0x20RowCount == 2) messageId = 0xac28;
                if (bidder0x20RowCount == 3) messageId = 0xac29;
            }
        }
        AuctionSub_SetWindowText(messageId, 0);
        AuctionSub_WaitWindowText(task);
        AuctionSub_WaitKeyOrTouch(task);
        if ((((u32)savedState->flagBytes[3] << 27) >> 31) && bidder0x20RowCount == linkedAreaCount) {
            AuctionSub_SetWindowText(0xac2b, 0);
            AuctionSub_WaitWindowText(task);
            AuctionSub_WaitKeyOrTouch(task);
            AuctionSub_SetWindowText(0xac2c, 0);
            AuctionSub_WaitWindowText(task);
            AuctionSub_WaitKeyOrTouch(task);
            if (!(((u32)savedState->flagBytes[5] << 25) >> 31)) {
                savedState->flagBytes[5] |= 0x40;
                AuctionSub_SetWindowText(0xac4e, 0);
                AuctionSub_WaitWindowText(task);
                AuctionSub_WaitKeyOrTouch(task);
                AuctionSub_SetWindowText(0xac4f, 0);
                AuctionSub_WaitWindowText(task);
                AuctionSub_WaitKeyOrTouch(task);
            }
        }
    }
    if (!(((u32)savedState->flagBytes[5] << 26) >> 31)) {
        savedState->flagBytes[5] |= 0x20;
        AuctionSub_SetWindowText(0xac4a, 0);
        AuctionSub_WaitWindowText(task);
        AuctionSub_WaitKeyOrTouch(task);
        AuctionSub_SetWindowText(0xac4b, 0);
        AuctionSub_WaitWindowText(task);
        AuctionSub_WaitKeyOrTouch(task);
    }
    AuctionSub_SetWindowText(0xac2d, 0);
    AuctionSub_WaitWindowText(task);
    AuctionSub_WaitKeyOrTouch(task);
    r4 = SaveData_GetByteVariable(0x16);
    switch (r4) {
    case 2: savedState->flagBytes[0] |= 2; break;
    case 5: savedState->flagBytes[0] |= 4; break;
    case 9: savedState->flagBytes[0] |= 8; break;
    case 10: savedState->flagBytes[0] |= 0x10; break;
    case 0x11: savedState->flagBytes[0] |= 0x20; break;
    }
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne()) {
        i = 0;
        goto c4;
        b4:
        gAuctionSub->detailRowMarked[i] = 1;
        i++;
        c4:
        if (i < 5) goto b4;
        AuctionSub_RebuildDetailDisplay(gAuctionSub->detailMode, 1, 0);
    }
    r5 = 0;
    switch (r4) {
    case 2:
        r4 = Auction_GetAssignmentGroupIndex(2);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(2) == 0x20) { SaveData_SetFlag(0x6da, 1); r5 = 1; }
            if (Auction_GetAssignedBidder(1) == 0x20) { SaveData_SetFlag(0x6db, 1); r5 = 1; }
            if (Auction_GetAssignedBidder(3) == 0x20) r5 = 1;
            if (r5 != 0) SaveData_SetFlag(0x700, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x700, 1);
            SaveData_SetFlag(0x701, 1);
        }
        break;
    case 5:
        r4 = Auction_GetAssignmentGroupIndex(5);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(5) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(4) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(6) == 0x20) { SaveData_SetFlag(0x6dd, 1); r5 = 1; }
            if (Auction_GetAssignedBidder(7) == 0x20) r5 = 1;
            if (r5 != 0) SaveData_SetFlag(0x702, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x702, 1);
            SaveData_SetFlag(0x703, 1);
        }
        break;
    case 9:
        r4 = Auction_GetAssignmentGroupIndex(9);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(9) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(8) == 0x20) { SaveData_SetFlag(0x6dc, 1); r5 = 1; }
            if (Auction_GetAssignedBidder(0xf) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(0x10) == 0x20) r5 = 1;
            if (r5 != 0) SaveData_SetFlag(0x704, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x704, 1);
            SaveData_SetFlag(0x705, 1);
        }
        break;
    case 10:
        r4 = Auction_GetAssignmentGroupIndex(10);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(10) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(11) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(14) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(12) == 0x20) r5 = 1;
            if (r5 != 0) SaveData_SetFlag(0x706, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x706, 1);
            SaveData_SetFlag(0x707, 1);
        }
        break;
    case 0x11:
        r4 = Auction_GetAssignmentGroupIndex(0x11);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(0x11) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(0xd) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(0x12) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(0x13) == 0x20) { SaveData_SetFlag(0x6de, 1); r5 = 1; }
            if (r5 != 0) SaveData_SetFlag(0x708, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x708, 1);
            SaveData_SetFlag(0x709, 1);
        }
        break;
    }
    r5 = AuctionSub_CreateThreeChoiceWindow(initialChoice);
    w4: if (Obj_GetStateById(r5) != 3) { task->yieldCallback(1); goto w4; }
    return r5;
}
