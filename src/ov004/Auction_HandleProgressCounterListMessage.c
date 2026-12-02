#include "pad.h"
#include "ui_object.h"
#include "auction_state.h"
#include "save_data.h"
#include "ui_list.h"
typedef struct {
    u8 pad[0x7c];
    UiList *list;
} AuctionProgressListWindowAccess;


extern AuctionControl gAuction;
extern s32 Stub_ReturnZero(AuctionProgressListWindowAccess *, s32);
extern void UiObj_SetRect(AuctionProgressListWindowAccess *, s32, s32, s32, s32);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, void *, s32, void *);
extern void *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiObj_ShowTree(AuctionProgressListWindowAccess *);
extern void Auction_DrawProgressCounterListItem(void);



extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void UiList_HandleInput(void *, s32, s32, s32, s32);
extern SaveAuctionState *Auction_GetSavedState(void);
extern void Auction_PlaySound(s32);

s32 Auction_HandleProgressCounterListMessage(AuctionProgressListWindowAccess *window, s32 *message)
{
    switch (message[0]) {
    case 1: {
        UiLayoutHeader *layoutRecord;
        UiChildListElement *listElement;
        void *layoutHandle = ((void *)gAuction.runtime->dslResource);
        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, layoutHandle, 6, window);
        }
        {
            UiObj_SetRect(window, layoutRecord->originX, layoutRecord->originY, layoutRecord->width, layoutRecord->height);
        }
        listElement = UiElement_FindById(&((UiObj *)window)->elementStorage, 0x15);
        window->list = listElement->childList;
        if (window->list != 0) window->list->actionSoundsSuppressed = 1;
        UiList_SetItemDrawCallback(window->list, Auction_DrawProgressCounterListItem);
        UiObj_ShowTree(window);
        break;
    }
    case 12: {
        s32 pressedKeys = Pad_GetPressed();
        s32 touchFlags = Touch_GetFlags();
        s32 repeatKeys, heldKeys;
        if (window->list->hitTestEnabled && window->list->inputEnabled && (touchFlags & 2)) {
            if (UiTextPanel_GetTouchStateById(0x81) == 3) pressedKeys = 2;
        }
        repeatKeys = Pad_GetRepeat();
        heldKeys = Pad_GetHeld();
        UiList_HandleInput(window->list, pressedKeys, repeatKeys, heldKeys, touchFlags);
        break;
    }
    case 13:
        switch (message[1]) {
        case 0x8001:
            if (gAuction.runtime->counterListActive != 0) gAuction.runtime->counterListAdvance = 1;
            break;
        case 0x8002:
            if (gAuction.runtime->counterListActive != 0) gAuction.runtime->counterListAdvance = 1;
            break;
        }
        break;
    case 4:
    case 5:
        break;
    case 8: {
        u8 *counterLimitRows = gAuction.runtime->progressCounterData;
        SaveAuctionState *counterRecord;
        u16 *targetCounters;
        s32 counterUpdatePerformed, newAnimationStarted;
        *(volatile s8 *)&gAuction.runtime->counterListTick = gAuction.runtime->counterListTick + 1;
        if ((gAuction.runtime->counterListTick & 0xf) == 0) {
            counterRecord = Auction_GetSavedState();
            counterUpdatePerformed = 0;
            newAnimationStarted = counterUpdatePerformed;
            targetCounters = (u16 *)(gAuction.runtime->progressCounterPairs);
    if (!newAnimationStarted && counterRecord->progressCounters[0] < targetCounters[0]) {
        counterRecord->progressCounters[0] = counterRecord->progressCounters[0] + 1;
        if (counterRecord->progressCounters[0] > 999) counterRecord->progressCounters[0] = 999;
        if (!(counterLimitRows[0] > counterRecord->progressCounters[0]) && !(((u32)counterRecord->flagBytes[4] << 30) >> 31)) {
            gAuction.runtime->counterActive[0] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[0] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[0] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[1] < targetCounters[1]) {
        counterRecord->progressCounters[1] = counterRecord->progressCounters[1] + 1;
        if (counterRecord->progressCounters[1] > 999) counterRecord->progressCounters[1] = 999;
        if (!(counterLimitRows[4] > counterRecord->progressCounters[1]) && !(((u32)counterRecord->flagBytes[4] << 29) >> 31)) {
            gAuction.runtime->counterActive[1] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[1] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[1] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[2] < targetCounters[2]) {
        counterRecord->progressCounters[2] = counterRecord->progressCounters[2] + 1;
        if (counterRecord->progressCounters[2] > 999) counterRecord->progressCounters[2] = 999;
        if (!(counterLimitRows[8] > counterRecord->progressCounters[2]) && !(((u32)counterRecord->flagBytes[4] << 28) >> 31)) {
            gAuction.runtime->counterActive[2] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[2] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[2] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[3] < targetCounters[3]) {
        counterRecord->progressCounters[3] = counterRecord->progressCounters[3] + 1;
        if (counterRecord->progressCounters[3] > 999) counterRecord->progressCounters[3] = 999;
        if (!(counterLimitRows[12] > counterRecord->progressCounters[3]) && !(((u32)counterRecord->flagBytes[4] << 27) >> 31)) {
            gAuction.runtime->counterActive[3] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[3] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[3] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[4] < targetCounters[4]) {
        counterRecord->progressCounters[4] = counterRecord->progressCounters[4] + 1;
        if (counterRecord->progressCounters[4] > 999) counterRecord->progressCounters[4] = 999;
        if (!(counterLimitRows[16] > counterRecord->progressCounters[4]) && !(((u32)counterRecord->flagBytes[4] << 26) >> 31)) {
            gAuction.runtime->counterActive[4] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[4] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[4] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[5] < targetCounters[5]) {
        counterRecord->progressCounters[5] = counterRecord->progressCounters[5] + 1;
        if (counterRecord->progressCounters[5] > 999) counterRecord->progressCounters[5] = 999;
        if (!(counterLimitRows[20] > counterRecord->progressCounters[5]) && !(((u32)counterRecord->flagBytes[4] << 25) >> 31)) {
            gAuction.runtime->counterActive[5] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[5] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[5] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[6] < targetCounters[6]) {
        counterRecord->progressCounters[6] = counterRecord->progressCounters[6] + 1;
        if (counterRecord->progressCounters[6] > 999) counterRecord->progressCounters[6] = 999;
        if (!(counterLimitRows[24] > counterRecord->progressCounters[6]) && !(((u32)counterRecord->flagBytes[4] << 24) >> 31)) {
            gAuction.runtime->counterActive[6] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[6] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[6] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[7] < targetCounters[7]) {
        counterRecord->progressCounters[7] = counterRecord->progressCounters[7] + 1;
        if (counterRecord->progressCounters[7] > 999) counterRecord->progressCounters[7] = 999;
        if (!(counterLimitRows[28] > counterRecord->progressCounters[7]) && !((u32)(counterRecord->flagBytes[5] << 31) >> 31)) {
            gAuction.runtime->counterActive[7] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[7] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[7] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[8] < targetCounters[8]) {
        counterRecord->progressCounters[8] = counterRecord->progressCounters[8] + 1;
        if (counterRecord->progressCounters[8] > 999) counterRecord->progressCounters[8] = 999;
        if (!(counterLimitRows[32] > counterRecord->progressCounters[8]) && !(((u32)counterRecord->flagBytes[5] << 30) >> 31)) {
            gAuction.runtime->counterActive[8] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[8] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[8] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[9] < targetCounters[9]) {
        counterRecord->progressCounters[9] = counterRecord->progressCounters[9] + 1;
        if (counterRecord->progressCounters[9] > 999) counterRecord->progressCounters[9] = 999;
        if (!(counterLimitRows[36] > counterRecord->progressCounters[9]) && !(((u32)counterRecord->flagBytes[5] << 29) >> 31)) {
            gAuction.runtime->counterActive[9] = 1;
        }
        if (gAuction.runtime->counterAnimationStages[9] == 0) {
            newAnimationStarted = 1;
            gAuction.runtime->counterAnimationStages[9] = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
            if (counterUpdatePerformed) {
                Auction_PlaySound(0x8007);
            } else {
                gAuction.runtime->counterListActive = 1;
            }
        }
        {
        s32 zeroValue, counterIndex;
        counterIndex = 0;
        zeroValue = counterIndex;
        goto cond;
body:
        {
            AuctionRuntime *runtimeBase = gAuction.runtime;
            s8 *animationStages = (s8 *)(s32)runtimeBase->counterAnimationStages;
            s8 animationStage = animationStages[counterIndex];
            if (animationStage != 0 && animationStage < 8) {
                s8 *animationTicks;
                runtimeBase->counterListActive = zeroValue;
                animationTicks = (s8 *)(gAuction.runtime->counterAnimationTicks);
                animationTicks[counterIndex] = animationTicks[counterIndex] + 1;
                if (gAuction.runtime->counterAnimationTicks[counterIndex] == 6) {
                    animationStages = (s8 *)(gAuction.runtime->counterAnimationStages);
                    animationStages[counterIndex] = animationStages[counterIndex] + 1;
                    gAuction.runtime->counterAnimationTicks[counterIndex] = zeroValue;
                }
            }
        }
        counterIndex++;
cond:
        if (counterIndex < 10) goto body;
        }
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
