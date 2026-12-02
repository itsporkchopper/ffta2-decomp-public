#include "pad.h"
#include "auction_state.h"
#pragma opt_lifetimes off

typedef struct {
    s16 x;
    s16 pad;
    s32 p4;
    s32 p8;
    void (*yieldCallback)(s32);
} AuctionMainTaskAccess;

typedef struct {
    u8 pad[0x7c];
    void *list;
} AuctionListWindowView;


#include "save_data.h"
extern AuctionControl gAuction;
extern void Auction_RunScreenFade(AuctionMainTaskAccess *, s32);

extern AuctionListWindowView *UiObj_Create(s32, s32, void *, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void Auction_ProcessProgressThresholdEvents(AuctionMainTaskAccess *);
extern void Auction_HandleProgressCounterListMessage(void);
extern void Auction_HandleProgressDetailListMessage(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void UiObj_SetVisible(AuctionListWindowView *, s32);
extern void Sound_PlayMenuEffect(s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);

extern void Touch_ClearFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void UiTextPanel_HideById(s32);
extern void UiObj_RequestDestroy(AuctionListWindowView *);
extern s32 UiObj_TestRegistryAbsence(AuctionListWindowView *);
extern SaveMainBlock *SaveData_GetMainBlock(void);

void Auction_RunProgressCounterResults(AuctionMainTaskAccess *task)
{
    s32 i;
    s32 z;
    AuctionListWindowView *counterListWindow;
    AuctionListWindowView *detailListWindow;
    s32 detailPanelAvailable;
    s32 flag;
    AuctionProgressCounterPair *runtimeCounterPairs;
    u32 n;
    AuctionProgressCounterPair *savedCounterPairs;
    s32 k;

    Auction_RunScreenFade(task, 0x20);
    Pad_ClearPressed();
    i = 0;
    z = i;
    goto c1;
b1:
    gAuction.runtime->counterActive[i] = z;
    gAuction.runtime->counterAnimationStages[i] = z;
    gAuction.runtime->counterAnimationTicks[i] = z;
    i++;
c1:
    if (i < 10) goto b1;
    gAuction.runtime->counterListTick = 0;
    gAuction.runtime->counterListAdvance = 0;
    gAuction.runtime->counterListActive = 0;
    k = 1;
    gAuction.runtime->counterRevealFlags = k;
    counterListWindow = UiObj_Create(0, 0x1c4, Auction_HandleProgressCounterListMessage, 0);
    UiObj_SetHitTestEnabled(counterListWindow->list, 0);
w1:
    if (gAuction.runtime->counterListActive == 0) {
        task->yieldCallback(k);
        goto w1;
    }
    Auction_ProcessProgressThresholdEvents(task);
    detailListWindow = UiObj_Create(0, 0x1c4, Auction_HandleProgressDetailListMessage, 0);
    flag = detailPanelAvailable = gAuction.runtime->detailPanelAvailable;
    if (flag != 0) {
        UiTextPanel_SetGroupOffset(0, 0, -0xac);
        UiTextPanel_Show(0, 0x80, 0x3e98, 0);
    }
    UiTextPanel_SetGroupOffset(2, 0, 0xad);
    UiTextPanel_Show(1, 0x81, 0x23de, 0);
    UiObj_SetHitTestEnabled(detailListWindow->list, 0);
    UiObj_SetVisible(detailListWindow, 0);
    if (detailPanelAvailable == 0) {
        UiObj_SetHitTestEnabled(counterListWindow->list, 1);
    }
loop:
    if (gAuction.runtime->counterListAdvance != 0) {
        Sound_PlayMenuEffect(4);
        goto done;
    }
    if (flag != 0) {
        Sound_PlayMenuEffect(0xc);
        UiObj_SetVisible(detailListWindow, 1);
        UiTextPanel_SetNormalBrightnessById(0x80, 0);
        UiObj_SetHitTestEnabled(detailListWindow->list, 1);
        gAuction.runtime->counterRevealFlags = 0;
        Pad_ClearPressed();
        for (;;) {
            k = Pad_GetPressed();
            if (gAuction.runtime->detailPanelShown != 0) {
                k = 2;
                Touch_ClearFlags();
                task->yieldCallback(1);
            }
            if (k & 2) {
                Sound_PlayMenuEffect(4);
                break;
            }
            task->yieldCallback(1);
        }
        Pad_ClearPressed();
        gAuction.runtime->counterRevealFlags = 1;
        UiObj_SetHitTestEnabled(counterListWindow->list, 1);
        UiObj_SetHitTestEnabled(detailListWindow->list, 0);
        UiObj_SetVisible(detailListWindow, 0);
        UiTextPanel_SetNormalBrightnessById(0x80, 1);
        flag = 0;
    }
    k = Pad_GetPressed();
    if (detailPanelAvailable != 0) {
        if (UiTextPanel_GetTouchStateById(0x80) == 3) {
            k = 0x400;
            Touch_ClearFlags();
            task->yieldCallback(1);
        }
    }
    if (detailPanelAvailable != 0 && (k & 0x400)) {
        Sound_PlayMenuEffect(0xc);
        UiObj_SetVisible(detailListWindow, 1);
        UiTextPanel_SetNormalBrightnessById(0x80, 0);
        UiObj_SetHitTestEnabled(counterListWindow->list, 0);
        UiObj_SetHitTestEnabled(detailListWindow->list, 1);
        gAuction.runtime->counterRevealFlags = 0;
        Pad_ClearPressed();
        for (;;) {
            k = Pad_GetPressed();
            if (gAuction.runtime->detailPanelShown != 0) {
                k = 2;
                Touch_ClearFlags();
                task->yieldCallback(1);
            }
            if (k & 2) {
                Sound_PlayMenuEffect(4);
                break;
            }
            task->yieldCallback(1);
        }
        Pad_ClearPressed();
        gAuction.runtime->counterRevealFlags = 1;
        UiObj_SetHitTestEnabled(counterListWindow->list, 1);
        UiObj_SetHitTestEnabled(detailListWindow->list, 0);
        UiObj_SetVisible(detailListWindow, 0);
        UiTextPanel_SetNormalBrightnessById(0x80, 1);
    }
    task->yieldCallback(1);
    goto loop;
done:
    Auction_RunScreenFade(task, 1);
    UiTextPanel_HideById(0x80);
    UiTextPanel_HideById(0x81);
    UiObj_RequestDestroy(counterListWindow);
    UiObj_RequestDestroy(detailListWindow);
    k = 1;
w2:
    if (UiObj_TestRegistryAbsence(counterListWindow) == 0) {
        task->yieldCallback(k);
        goto w2;
    }
    k = 1;
w3:
    if (UiObj_TestRegistryAbsence(detailListWindow) == 0) {
        task->yieldCallback(k);
        goto w3;
    }
    runtimeCounterPairs = (AuctionProgressCounterPair *)(gAuction.runtime->progressCounterPairs);
    savedCounterPairs = (AuctionProgressCounterPair *)SaveData_GetMainBlock()->auction.progressCounters;
    n = 5;
    do {
        *savedCounterPairs = *runtimeCounterPairs;
        runtimeCounterPairs++;
        savedCounterPairs++;
    } while (--n != 0);
}
