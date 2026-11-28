#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct { u16 a, b; } AuctionProgressCounterPair;
typedef struct { u8 low : 4; u8 bit4 : 1; } FlagA1;
typedef struct { s32 indicatorTask; s32 pad[4]; s32 stopRequested; } AuctionBidderIndicatorTaskRecordView;
typedef struct {
    u8 pad0[0x34];
    s32 bidderDisplayWindowId;
    s32 blinkIndicatorWindowId;
    u8 pad1[0x60 - 0x3c];
    s32 progressCounter;
    u8 pad2[0x68 - 0x64];
    s32 selectedBidderSlot;
    u8 pad3[0xcc - 0x6c];
    s32 progressThresholdCount;
    s32 progressThresholds[1];
    u8 pad4[0x954 - 0xd4];
    u8 *progressRecordTable;
    u8 pad5[0x96d - 0x958];
    s8 progressThresholdIndex;
    s8 processedThresholdCount;
    u8 bidderProgressActive;
    u8 pad6[0x972 - 0x970];
    s8 currentAreaIndex;
    s8 areaCount;
    u8 pad7[0x9ac - 0x974];
    s32 listedTextObjectIds[16];
    s32 listedTextObjectCount;
    s32 f9f0;
    AuctionProgressCounterPair progressCounterPairs[5];
    u8 pad8[0xa58 - 0xa08];
    AuctionBidderIndicatorTaskRecordView bidderIndicatorTaskRecords[32];
    u8 pad9[0xd58 - 0xd58];
    u8 pad10[0xd84 - 0xd58];
    s32 rankEffectHandle;
    u8 pad11[0xd8c - 0xd88];
    s8 pendingAreaIds[5];
    s8 assignmentAreaIds[5];
} AuctionMainRuntimeAccess;
typedef struct { u8 *mainGraphicsRequests; u32 auxGraphicsRequestsAddress; AuctionMainRuntimeAccess *runtime; } AuctionMainGlobalAccess;
typedef struct { s16 taskOrderId; s16 y; s32 p4; s32 p8; void (*yieldCallback)(s32); } AuctionMainTaskAccess;
typedef struct { u8 pad[0x1c]; } T1;

extern AuctionMainGlobalAccess gAuction;
extern s8 gAuctionSelectedAreaId;

extern u8 *Auction_GetSavedState(void);
extern void Auction_InitializeRuntimeResources(AuctionMainTaskAccess *);
extern void Auction_CreateSpriteSystem(void);
extern s32 Auction_IsSpriteSystemReady(void);
extern u8 *SaveData_GetMainBlock(void);
extern u8 *Task_Create(s32, void *, s32, s32);
extern void Auction_ProcessBidderAnimationRequestsTask(void);
extern void Auction_UploadMainGraphicsAndCreateText(AuctionMainTaskAccess *);
extern void Auction_ReplaceRecordOrItemTextObject(s32);
extern void Auction_WriteSelectionStateGlyph(void);
extern void Auction_QueueMainTilemaps(void);
extern void Task_Pause(void *);
extern s32 Auction_RunRecordChoiceLoop(AuctionMainTaskAccess *);
extern s32 UiObj_Create(s32, s32, void *, s32);
extern void Auction_HandleBidderDisplayMessage(void);
extern void Auction_HandleBlinkIndicatorMessage(void);
extern void Auction_InitializeBidderDisplaySprites(AuctionMainTaskAccess *);
extern void Task_Resume(void *);
extern s32 Auction_CreateTextObject(s32, s32, s32);
extern void Auction_WriteFixedOrCopiedSixByTwoTileBlock(s32);
extern void Auction_RunScreenFade(AuctionMainTaskAccess *, s32);
extern void Auction_ShowRoundOpeningMessage(AuctionMainTaskAccess *);
extern void Auction_RunBlinkSpriteMessageSequence(AuctionMainTaskAccess *);
extern void Auction_RegisterInputHitRects(void);
extern s32 EventAudio_GetPlayer(s32);
extern void Auction_RunConfiguredBidderCountTransfer(AuctionMainTaskAccess *);
extern void SndPlayer_FadeVolume(s32, s32, s32);
extern void Auction_PlayRoundStartSoundTask(void);
extern void Auction_PlayRoundEndSoundTask(void);
extern void Auction_ProcessBidderStateAndCountdownTask(void);
extern s32 EfxCommon_CreateInstanceHandleFromByteId(s32, s32, s32);
extern void EfxCommon_TryStartSequence(s32, s32);
extern s32 Efx_GetHandleStatus(s32);
extern void Task_Kill(void *);
extern void Auction_PlaySound(s32);
extern void Auction_ResetBidderSchedulingState(void);
extern void Auction_InitializeBidderCountdowns(void);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, s32, s32, s32);
extern void Touch_ClearFlags(void);
extern void Auction_HandleBidderSlotInput(u32, u32);
extern void Auction_ProcessBidderSlotSelections(void *);
extern void Auction_UpdateRankMatchedBidderRequests(s32, void *);
extern void Auction_WriteBidderSlotTilemap(void);
extern s32 Auction_HasPendingBidderNodeMotion(void);
extern void Auction_UpdateBidderAnimationRequests(void);
extern void Auction_RunBidderRankEffects(AuctionMainTaskAccess *);
extern void Auction_RunPendingBidderSlotEffects(AuctionMainTaskAccess *);
extern s32 Auction_IsBidderOrderValueLimitReached(void);
extern s32 Auction_HandleRoundExitChoiceInput(AuctionMainTaskAccess *, u32);
extern void Auction_UnregisterInputHitRects(void);
extern s32 Auction_GetBidderListCount(void);
extern void Auction_WaitForBidderTaskListEmpty(AuctionMainTaskAccess *);
extern void Auction_BuildBidderOrderWithRandomTies(void);
extern void Auction_PresentAndStoreBidderResult(AuctionMainTaskAccess *, s32, s32);
extern void Auction_IncrementSpecialBidderOrderCounter(void *);
extern void Auction_WaitAndReleaseBidderSpriteContexts(AuctionMainTaskAccess *);
extern void Auction_DestroyListedUiObjects(void);
extern void UiObj_RequestDestroy(s32);
extern void Auction_RunBidderSequenceWithSpriteContexts(AuctionMainTaskAccess *, s32, s32);
extern void Auction_ResetAllBidderCountTransferStates(void);
extern void Auction_RunProgressCounterResults(AuctionMainTaskAccess *);
extern s32 EventScript_GetSavedEventState(void);
extern s32 SaveData_GetCalendarMonth(void);
extern void SaveData_SetByteVariable(s32, s32);
extern void SaveData_SetFlag(s32, s32);
extern void Auction_DestroySpriteSystem(void);
extern void Auction_ReleaseRuntimeResources(AuctionMainTaskAccess *);

#define DD (gAuction.runtime)
#define REG (*(volatile u16 *)0x4000304)

void Auction_Main(AuctionMainTaskAccess *task)
{
    u8 touchX, touchY;
    s32 orderLimitReached;
    u8 *bidderAnimationTask;
    u16 *progressCounters;
    u8 *bidderCountdownTask;
    s32 audioPlayer;
    u8 *auctionRecord;
    u32 touchFlags;
    u32 pressedKeys, heldKeys;
    s32 sequenceEffectHandle;
    s32 i;
    u8 *soundTask;

    auctionRecord = Auction_GetSavedState();
    Auction_InitializeRuntimeResources(task);
    gAuctionSelectedAreaId = DD->pendingAreaIds[DD->currentAreaIndex];
    Auction_CreateSpriteSystem();
    i = 1;
    goto wa;
wa1:
    task->yieldCallback(i);
wa:
    if (Auction_IsSpriteSystemReady() == 0) goto wa1;
    progressCounters = &DD->progressCounterPairs[0].a;
    {
        u32 remainingCounterPairs;
        AuctionProgressCounterPair *destinationCounterPairs;
        AuctionProgressCounterPair *savedCounterPairs;
        savedCounterPairs = (AuctionProgressCounterPair *)(SaveData_GetMainBlock() + 0x1ec + 0x2800);
        destinationCounterPairs = (AuctionProgressCounterPair *)progressCounters;
        remainingCounterPairs = 5;
        do {
            *destinationCounterPairs = *savedCounterPairs;
            savedCounterPairs++;
            destinationCounterPairs++;
        } while (--remainingCounterPairs);
    }
    i = 0;
    DD->currentAreaIndex = 0;
    goto cs;
bs:
    if (DD->assignmentAreaIds[i] == 0) goto fs;
    i++;
cs:
    if (i < 5) goto bs;
fs:
    ((volatile AuctionMainGlobalAccess *)&gAuction)->runtime->areaCount = i;
    bidderAnimationTask = Task_Create(6, Auction_ProcessBidderAnimationRequestsTask, 0x1000, task->taskOrderId);
    Auction_UploadMainGraphicsAndCreateText(task);
    Auction_ReplaceRecordOrItemTextObject(gAuctionSelectedAreaId);
    Auction_WriteSelectionStateGlyph();
    Auction_QueueMainTilemaps();
top:
    Task_Pause(bidderAnimationTask);
    if (Auction_RunRecordChoiceLoop(task) != 0) goto end;
    DD->progressCounter = 0;
    DD->bidderDisplayWindowId = UiObj_Create(0, 0x7c, Auction_HandleBidderDisplayMessage, 0);
    if (((FlagA1 *)(auctionRecord + 0xa1))->bit4 == 0) {
        DD->blinkIndicatorWindowId = UiObj_Create(0, 0x80, Auction_HandleBlinkIndicatorMessage, 0);
    }
    Auction_InitializeBidderDisplaySprites(task);
    Task_Resume(bidderAnimationTask);
    {
        s32 textObjectId = Auction_CreateTextObject(0x3e97, 0x17, 0x16);
        DD->listedTextObjectIds[DD->listedTextObjectCount++] = textObjectId;
    }
    Auction_WriteFixedOrCopiedSixByTwoTileBlock(0);
    Auction_WriteSelectionStateGlyph();
    Auction_QueueMainTilemaps();
    task->yieldCallback(4);
    Auction_RunScreenFade(task, 0);
    Auction_ShowRoundOpeningMessage(task);
    Auction_RunBlinkSpriteMessageSequence(task);
    Auction_RegisterInputHitRects();
    audioPlayer = EventAudio_GetPlayer(0);
    Auction_RunConfiguredBidderCountTransfer(task);
    if (audioPlayer != 0) {
        SndPlayer_FadeVolume(audioPlayer, 0x3c, 0x32);
        task->yieldCallback(0x3c);
    }
    soundTask = Task_Create(6, Auction_PlayRoundStartSoundTask, 0x400, task->taskOrderId);
    sequenceEffectHandle = EfxCommon_CreateInstanceHandleFromByteId(6, 0, 0);
    EfxCommon_TryStartSequence(sequenceEffectHandle, 1);
w3:
    if (Efx_GetHandleStatus(sequenceEffectHandle) == 0) {
        sequenceEffectHandle = 0;
    } else {
        task->yieldCallback(1);
        goto w3;
    }
    Task_Kill(soundTask);
    task->yieldCallback(8);
    Auction_PlaySound(0x801c);
    task->yieldCallback(0x20);
    if (audioPlayer != 0) {
        SndPlayer_FadeVolume(audioPlayer, 0x3c, 0x64);
        task->yieldCallback(0x3c);
    }
    Auction_ResetBidderSchedulingState();
    DD->bidderProgressActive = 1;
    (*progressCounters)++;
    if (*progressCounters > 999) *progressCounters = 999;
    bidderCountdownTask = Task_Create(6, Auction_ProcessBidderStateAndCountdownTask, 0x1000, task->taskOrderId);
    Auction_InitializeBidderCountdowns();
    orderLimitReached = 0;
    task->yieldCallback(1);
loop:
    pressedKeys = Pad_GetPressed();
    heldKeys = Pad_GetHeld();
    touchFlags = Touch_GetFlags();
    if (touchFlags & 5) {
        if (Touch_GetPos(&touchX, &touchY) != 0) {
            s32 hitRectId = HitRects_FindAt((u8 *)DD + 0x8dac, touchX, touchY, 4);
            s32 touchKeyMask = 0;
            switch (hitRectId) {
            case 2: touchKeyMask = 1; break;
            case 3: touchKeyMask = 2; break;
            case 5: touchKeyMask = 0x100; break;
            case 0: touchKeyMask = 0x400; break;
            case 1: touchKeyMask = 0x800; break;
            case 4:
                if (touchFlags & 4) {
                    touchKeyMask = 8;
                    Touch_ClearFlags();
                }
                break;
            }
            if (touchKeyMask != 0) {
                if (touchFlags & 4) pressedKeys |= touchKeyMask;
                else heldKeys |= touchKeyMask;
            }
        }
    }
    Auction_HandleBidderSlotInput(pressedKeys, heldKeys);
    if (DD->progressThresholdIndex < DD->progressThresholdCount) {
        s32 scheduledCounterValue = DD->progressThresholds[DD->progressThresholdIndex];
        if (scheduledCounterValue >= 0 && DD->progressCounter == scheduledCounterValue) {
            Auction_ProcessBidderSlotSelections(progressCounters);
            Auction_UpdateRankMatchedBidderRequests(DD->progressThresholdIndex, progressCounters);
            Auction_WriteBidderSlotTilemap();
            Auction_QueueMainTilemaps();
            DD->processedThresholdCount = DD->processedThresholdCount + 1;
            DD->rankEffectHandle = EfxCommon_CreateInstanceHandleFromByteId(1, 0, 0);
            EfxCommon_TryStartSequence(DD->rankEffectHandle, 1);
            Auction_PlaySound(0x8018);
            Auction_UpdateBidderAnimationRequests();
w4:
            if (Auction_HasPendingBidderNodeMotion() != 0) {
                task->yieldCallback(1);
                goto w4;
            }
            Auction_RunBidderRankEffects(task);
            Auction_RunPendingBidderSlotEffects(task);
w5:
            if (Efx_GetHandleStatus(DD->rankEffectHandle) != 0) {
                task->yieldCallback(1);
                goto w5;
            }
            DD->rankEffectHandle = 0;
            if (Auction_IsBidderOrderValueLimitReached() != 0) {
                orderLimitReached = 1;
                goto after;
            }
            if (DD->progressThresholdIndex + 1 == DD->progressThresholdCount) goto after;
            DD->progressThresholdIndex = DD->progressThresholdIndex + 1;
            Auction_InitializeBidderCountdowns();
        }
    }
    DD->progressCounter++;
    {
        u8 *progressTableBase = (u8 *)DD->progressRecordTable;
        s32 counterLimit = *(u16 *)(progressTableBase + gAuctionSelectedAreaId * 0x1c + 8);
        if (DD->progressCounter >= counterLimit) DD->progressCounter = counterLimit;
    }
    if (DD->progressThresholdIndex + 1 != DD->progressThresholdCount) {
        if (Auction_HandleRoundExitChoiceInput(task, pressedKeys) != 0) {
            Auction_UnregisterInputHitRects();
            goto after;
        }
    }
    task->yieldCallback(1);
    goto loop;
after:
    if (DD->f9f0 == 0) {
        if (orderLimitReached == 0) {
            u8 *progressRecord = DD->progressRecordTable + gAuctionSelectedAreaId * 0x1c;
            s32 counterLimit;
            for (;;) {
                DD->progressCounter++;
                counterLimit = *(u16 *)(progressRecord + 8);
                if (DD->progressCounter >= counterLimit) break;
                task->yieldCallback(1);
            }
            DD->progressCounter = counterLimit;
        }
        i = 0;
        goto c6;
b6:
        *(u16 *)((u8 *)DD + i * 0xc + 0xa12) = 0;
        i++;
c6:
        if (i < Auction_GetBidderListCount()) goto b6;
        task->yieldCallback(0x1e);
        i = 0;
        goto c7;
b7:
        if (DD->bidderIndicatorTaskRecords[i].indicatorTask != 0) DD->bidderIndicatorTaskRecords[i].stopRequested = 1;
        i++;
c7:
        if (i < 0x20) goto b7;
        Auction_WaitForBidderTaskListEmpty(task);
        if (audioPlayer != 0) {
            SndPlayer_FadeVolume(audioPlayer, 0x3c, 0x32);
            task->yieldCallback(0x3c);
        }
        Auction_UnregisterInputHitRects();
        Auction_PlaySound(0x801d);
        task->yieldCallback(0x18);
        soundTask = Task_Create(6, Auction_PlayRoundEndSoundTask, 0x400, task->taskOrderId);
        sequenceEffectHandle = EfxCommon_CreateInstanceHandleFromByteId(7, 0, 0);
        EfxCommon_TryStartSequence(sequenceEffectHandle, 1);
w8:
        if (Efx_GetHandleStatus(sequenceEffectHandle) == 0) {
            sequenceEffectHandle = 0;
        } else {
            task->yieldCallback(1);
            goto w8;
        }
        Task_Kill(soundTask);
        if (audioPlayer != 0) {
            SndPlayer_FadeVolume(audioPlayer, 0x3c, 0x64);
            task->yieldCallback(0x3c);
        }
        Auction_BuildBidderOrderWithRandomTies();
        Auction_PresentAndStoreBidderResult(task, 0, orderLimitReached);
        Auction_IncrementSpecialBidderOrderCounter(progressCounters);
        Auction_RunScreenFade(task, 1);
        REG &= ~0x8000;
    }
    Auction_WaitAndReleaseBidderSpriteContexts(task);
    Auction_DestroyListedUiObjects();
    UiObj_RequestDestroy(DD->bidderDisplayWindowId);
    if (DD->blinkIndicatorWindowId != 0) {
        UiObj_RequestDestroy(DD->blinkIndicatorWindowId);
        DD->blinkIndicatorWindowId = 0;
    }
    if (sequenceEffectHandle != 0) {
w9:
        if (Efx_GetHandleStatus(sequenceEffectHandle) != 0) {
            task->yieldCallback(1);
            goto w9;
        }
    }
    task->yieldCallback(1);
    if (DD->f9f0 != 0) {
        Auction_RunBidderSequenceWithSpriteContexts(task, 0xabe7, DD->progressThresholdIndex);
        DD->f9f0 = 0;
        Auction_ResetAllBidderCountTransferStates();
    }
    i = 0;
    goto c10;
b10:
    if (DD->bidderIndicatorTaskRecords[i].indicatorTask != 0) DD->bidderIndicatorTaskRecords[i].stopRequested = 1;
    i++;
c10:
    if (i < 0x20) goto b10;
    Auction_WaitForBidderTaskListEmpty(task);
    Task_Kill(bidderCountdownTask);
    DD->bidderProgressActive = 0;
    DD->currentAreaIndex = DD->currentAreaIndex + 1;
    if (DD->pendingAreaIds[DD->currentAreaIndex] != 0) goto top;
end:
    REG &= ~0x8000;
    Auction_UnregisterInputHitRects();
    Task_Kill(bidderAnimationTask);
    Auction_RunProgressCounterResults(task);
    if (EventScript_GetSavedEventState() == 0x172) {
        SaveData_SetByteVariable(0xc3, SaveData_GetCalendarMonth());
    }
    SaveData_SetFlag(0x3a, 1);
    SaveData_SetFlag(0x711, 1);
    SaveData_SetFlag(0x4a, 1);
    Auction_DestroySpriteSystem();
    Auction_ReleaseRuntimeResources(task);
}
