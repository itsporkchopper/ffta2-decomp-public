#include "task.h"
#include "auction_sub_state.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
#include "save_data.h"

extern AuctionSubState *gAuctionSub;
extern s8 gAuctionOutcomeSequencePending;
extern s8 gAuctionSubInitialBranchEntered;
extern SaveAuctionState *Auction_GetSavedState(void);
extern u16 *Scene_GetPreviousState(void);
extern void AuctionSub_Initialize(AuctionSubTaskView *);
extern void AuctionSub_InitializeTypeValueRows(void);
extern void AuctionSub_ClearSpriteActiveFlags(void);
extern void AuctionSub_EnableSpriteDrawing(void);
extern void AuctionSub_DrawSpriteEntries(TaskRecord *task);
extern void AuctionSub_RebuildDetailDisplay(s32, s32, s32);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void EventScript_SetOverlayLoadHandshakeState(s32);
extern s32 EventScript_IsQueueActive(void);
extern u32 Unit_ResolveSelector(u32 selector);
extern u32 Unit_GetFaceTextureId(u32 unitAddress);
extern void EventScript_EnsureChoiceFaceTexture(s32, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 AuctionSub_RunInitialChoiceSequence(AuctionSubTaskView *, s32);
extern s32 AuctionSub_RunFollowupChoiceSequence(AuctionSubTaskView *, s32);
extern s32 AuctionSub_RunActionChoiceList(AuctionSubTaskView *);
extern u8 SaveData_GetByteVariable(s32);
extern void AuctionSub_BuildBidderList(s32 auctionAreaId);
extern void Auction_RunScreenFade(AuctionSubTaskView *, s32);
extern void AuctionSub_Shutdown(AuctionSubTaskView *, s32, s32);
extern void AuctionSub_RunCounterAndFlagLists(AuctionSubTaskView *);
extern void SaveData_SetFlag(s32, s32);

s32 AuctionSub_Main(AuctionSubTaskView *task)
{
    s32 st;
    SaveAuctionState *savedState = Auction_GetSavedState();
    u16 *previousSceneState = Scene_GetPreviousState();
    u8 *unitRosterBase;

    AuctionSub_Initialize(task);
    AuctionSub_InitializeTypeValueRows();
    AuctionSub_ClearSpriteActiveFlags();
    AuctionSub_EnableSpriteDrawing();
    Task_SetPostCallback((TaskRecord *)task, AuctionSub_DrawSpriteEntries);
    gAuctionSub->detailMode = 0;
    AuctionSub_RebuildDetailDisplay(gAuctionSub->detailMode, *previousSceneState != 6, 0);
    st = 0;
    if (*previousSceneState == 6) st = 1;
    unitRosterBase = SaveData_GetUnitRosterBase();
    gAuctionSub->availableBalance = SAVE_MAIN_BLOCK_FROM_ROSTER(unitRosterBase)->chargeAmount;
    EventScript_SetOverlayLoadHandshakeState(2);
    w1: if (EventScript_IsQueueActive() != 0) { task->yieldCallback(1); goto w1; }
    EventScript_EnsureChoiceFaceTexture(
        Unit_GetFaceTextureId(Unit_ResolveSelector(0x1b)), 1);
    w2: if (UiResource_AreLoadsComplete() == 0) { task->yieldCallback(1); goto w2; }
    for (;;) {
        gAuctionSub->availableBalance = SAVE_MAIN_BLOCK_FROM_ROSTER(unitRosterBase)->chargeAmount;
        if (gAuctionSubInitialBranchEntered == 0 && gAuctionOutcomeSequencePending == 0) {
            gAuctionSubInitialBranchEntered = 1;
            st = AuctionSub_RunInitialChoiceSequence(task, st);
        } else {
            st = AuctionSub_RunFollowupChoiceSequence(task, st);
        }
        switch (st) {
        case 0:
            if (((u32)savedState->flagBytes[3] << 28) >> 31) {
                if (AuctionSub_RunActionChoiceList(task) == 0) continue;
            }
            AuctionSub_BuildBidderList(SaveData_GetByteVariable(0x16));
            Auction_RunScreenFade(task, 1);
            SAVE_MAIN_BLOCK_FROM_ROSTER(unitRosterBase)->chargeAmount = gAuctionSub->availableBalance;
            AuctionSub_Shutdown(task, 1, 0);
            return 2;
        case 2:
            AuctionSub_RunCounterAndFlagLists(task);
            break;
        case 1:
            Auction_RunScreenFade(task, 0x21);
            AuctionSub_Shutdown(task, 0, 2);
            SaveData_SetFlag(0x711, 1);
            return 3;
        case 4:
            gAuctionOutcomeSequencePending = 0;
            gAuctionSubInitialBranchEntered = 0;
            AuctionSub_Shutdown(task, 0, 1);
            return 1;
        }
    }
}
