#include "pad.h"
#include "auction_state.h"
#include "save_data.h"
extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionRecordChoiceTaskPrefixView;

extern s8 gAuctionSelectedAreaId;
extern u16 gTextSubstitutionToken15MessageId;
extern int gAuctionTextToken27Value;
extern int gAuctionTextToken28Value;

extern int UiObj_Create(int, int, void *, int);

extern void Touch_ClearFlags(void);
extern void Auction_InitializeBidderSlots(void);
extern void Auction_WriteBidderSlotTilemap(void);
extern void Auction_WriteFixedOrCopiedSixByTwoTileBlock(int);
extern void Auction_ReplaceRecordOrItemTextObject(int);
extern void Auction_WriteOrdinalAndCountGlyphs(int, int);
extern void Auction_WriteSelectionStateGlyph(void);
extern void Auction_QueueMainTilemaps(void);
extern void Auction_SetPresentBidderFlags(void);
extern void Auction_RunScreenFade(AuctionRecordChoiceTaskPrefixView *, int);
extern SaveAuctionState *Auction_GetSavedState(void);
extern u32 SaveData_GetByteVariable(u32);
extern u32 Auction_GetAssignmentGroupIndex(u32);
extern int Auction_GetAssignmentGroupFlagMaskOne(int);
extern void Text_SetPrimaryArgument(int);
extern void Text_SetSecondaryArgument(int);
extern int Auction_LoadItemIconAndGetBankIndex(AuctionRecordChoiceTaskPrefixView *, int);
extern int Auction_ShowChoiceMessageWithDescription(AuctionRecordChoiceTaskPrefixView *, int, int);
extern void Auction_ReleaseItemIcon(int);
extern int Auction_ShowChoiceMessage(AuctionRecordChoiceTaskPrefixView *, int, int);
extern void UiObj_SetVisible(int, int);
extern void Auction_ResetBidderSlotSelections(void);
extern void Auction_RunBidderSequenceWithSpriteContexts(AuctionRecordChoiceTaskPrefixView *, int, int);
extern void Auction_ResetAllBidderCountTransferStates(void);
extern void UiObj_RequestDestroy(int);
extern int UiObj_TestRegistryAbsence(int);
extern void Auction_DestroyListedUiObjects(void);
extern void Auction_LoadRecordProgressThresholds(int);
extern void Auction_HandleRecordChoiceLayout0Message(void);
extern void Auction_HandleAreaAssignmentDisplayMessage(void);
extern void Auction_HandleRecordChoiceLayout4Message(void);

#pragma opt_lifetimes off
int Auction_RunRecordChoiceLoop(AuctionRecordChoiceTaskPrefixView *task)
{
    int layout0Widget, areaAssignmentWidget, layout4Widget;
    int r10, itemIconBankIndex, recordItemId;
    AuctionRuntime *auctionRuntime;
    SaveAuctionState *auctionSavedState;
    int selectedAreaId;

    gAuction.runtime->listedTextObjectCount = 0;
    auctionRuntime = gAuction.runtime;
    selectedAreaId = auctionRuntime->pendingAreaIds[auctionRuntime->currentAreaIndex];
    gAuctionSelectedAreaId = selectedAreaId;
    auctionRuntime->progressCounter = 0;
    layout0Widget = UiObj_Create(0, 0x7c, Auction_HandleRecordChoiceLayout0Message, 0);
    areaAssignmentWidget = UiObj_Create(0, 0x7c, Auction_HandleAreaAssignmentDisplayMessage, 0);
    layout4Widget = UiObj_Create(0, 0x7c, Auction_HandleRecordChoiceLayout4Message, 0);
    Pad_ClearPressed();
    Touch_ClearFlags();
    Auction_InitializeBidderSlots();
    gAuction.runtime->recordChoiceStarted = 1;
    for (;;) {
        if (gAuction.runtime->recordChoiceDone != 0) break;
        task->yieldCallback(1);
    }
    Auction_WriteBidderSlotTilemap();
    Auction_WriteFixedOrCopiedSixByTwoTileBlock(1);
    Auction_ReplaceRecordOrItemTextObject(gAuctionSelectedAreaId);
    Auction_WriteOrdinalAndCountGlyphs(gAuction.runtime->currentAreaIndex, gAuction.runtime->areaCount);
    Auction_WriteSelectionStateGlyph();
    Auction_QueueMainTilemaps();
    Auction_SetPresentBidderFlags();
    task->yieldCallback(4);
    Auction_RunScreenFade(task, 0);
    auctionSavedState = Auction_GetSavedState();
    for (;;) {
        auctionRuntime = gAuction.runtime;
        selectedAreaId = ((s8 *)(s32)auctionRuntime->pendingAreaIds)[auctionRuntime->currentAreaIndex];
        ((s8 *)(s32)auctionRuntime->pendingAreaIds)[auctionRuntime->currentAreaIndex] = 0;
        gAuctionSelectedAreaId = selectedAreaId;
        gTextSubstitutionToken15MessageId = selectedAreaId + 0xfa0;
        if (selectedAreaId == 0) {
            r10 = 1;
            break;
        }
        for (;;) {
            r10 = Auction_GetAssignmentGroupIndex(SaveData_GetByteVariable(0x16));
            auctionRuntime = gAuction.runtime;
            gAuctionTextToken27Value = auctionRuntime->currentAreaIndex + 1;
            gAuctionTextToken28Value = auctionRuntime->areaCount;
            gTextSubstitutionToken15MessageId = gAuctionSelectedAreaId + 0xfa0;
            recordItemId = auctionSavedState->areaLotItemIds[gAuctionSelectedAreaId];
            Text_SetPrimaryArgument(recordItemId);
            Text_SetSecondaryArgument(1);
            itemIconBankIndex = Auction_LoadItemIconAndGetBankIndex(task, recordItemId);
            { int assignmentGroupIndex = r10; r10 = 0xac22; if (Auction_GetAssignmentGroupFlagMaskOne(assignmentGroupIndex) != 0) r10 = 0xac23; }
            r10 = Auction_ShowChoiceMessageWithDescription(task, r10, 0x10);
            Auction_ReleaseItemIcon(itemIconBankIndex);
            if (r10 == 0) goto done;
            if (Auction_ShowChoiceMessage(task, 0xac20, 0x20) == 0) break;
        }
        Auction_RunScreenFade(task, 1);
        UiObj_SetVisible(layout0Widget, 0);
        UiObj_SetVisible(areaAssignmentWidget, 0);
        UiObj_SetVisible(layout4Widget, 0);
        gAuction.runtime->roundExitChoice = 1;
        Auction_ResetBidderSlotSelections();
        Auction_RunBidderSequenceWithSpriteContexts(task, 0xac21, 0);
        gAuction.runtime->roundExitChoice = 0;
        UiObj_SetVisible(layout0Widget, 1);
        UiObj_SetVisible(areaAssignmentWidget, 1);
        UiObj_SetVisible(layout4Widget, 1);
        Auction_ResetAllBidderCountTransferStates();
        gAuction.runtime->progressCounter = 0;
        auctionRuntime = gAuction.runtime;
        auctionRuntime->currentAreaIndex = auctionRuntime->currentAreaIndex + 1;
        auctionRuntime = gAuction.runtime;
        selectedAreaId = auctionRuntime->currentAreaIndex;
        selectedAreaId = ((s8 *)(s32)auctionRuntime->pendingAreaIds)[selectedAreaId];
        if (selectedAreaId != 0) {
            gAuctionSelectedAreaId = selectedAreaId;
            gAuction.runtime->recordTextRefreshPending = 1;
            Auction_ReplaceRecordOrItemTextObject(gAuctionSelectedAreaId);
            Auction_WriteOrdinalAndCountGlyphs(gAuction.runtime->currentAreaIndex, gAuction.runtime->areaCount);
            Auction_WriteSelectionStateGlyph();
            Auction_QueueMainTilemaps();
            task->yieldCallback(4);
            Auction_RunScreenFade(task, 0);
        }
    }
done:
    Auction_RunScreenFade(task, 1);
    *(vu16 *)0x04000304 |= 0x8000;
    UiObj_RequestDestroy(layout0Widget);
    UiObj_RequestDestroy(areaAssignmentWidget);
    UiObj_RequestDestroy(layout4Widget);
    for (;;) {
        if (UiObj_TestRegistryAbsence(layout0Widget) != 0) break;
        task->yieldCallback(1);
    }
    for (;;) {
        if (UiObj_TestRegistryAbsence(areaAssignmentWidget) != 0) break;
        task->yieldCallback(1);
    }
    for (;;) {
        if (UiObj_TestRegistryAbsence(layout4Widget) != 0) break;
        task->yieldCallback(1);
    }
    Auction_DestroyListedUiObjects();
    Auction_LoadRecordProgressThresholds(gAuctionSelectedAreaId);
    gAuction.runtime->currentBidderId = 0;
    gAuction.runtime->progressThresholdIndex = 0;
    gAuction.runtime->processedThresholdCount = 0;
    Auction_ResetBidderSlotSelections();
    return r10;
}
