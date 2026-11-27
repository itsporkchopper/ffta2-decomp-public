#include "types.h"
#pragma opt_lifetimes off

typedef struct AuctionSubTaskView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
typedef struct AuctionSubListWindowView { u8 pad[0x7c]; void *listState; } AuctionSubListWindowView;
typedef struct AuctionSubListControlView { u8 pad[0x3ee]; s8 counterWindowState; u8 pad1[4]; s8 flagListExitRequested; s32 counterLabelFlag; } AuctionSubListControlView;
extern AuctionSubListControlView *gAuctionSub;
extern AuctionSubListWindowView *UiObj_Create(s32, s32, void *, s32);
extern void AuctionSub_HandleCounterListMessage(void);
extern void AuctionSub_HandleFlagChoiceListMessage(void);
extern void AuctionSub_HasAnyProgressChoiceFlag(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void UiObj_SetVisible(void *, s32);
extern u32 Pad_GetPressed(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void Touch_ClearFlags(void);
extern void Sound_PlayMenuEffect(s32);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern void Pad_ClearPressed(void);
extern void UiTextPanel_HideById(s32);
extern void UiObj_RequestDestroy(void *);
extern s32 UiObj_TestRegistryAbsence(void *);

void AuctionSub_RunCounterAndFlagLists(AuctionSubTaskView *task)
{
    AuctionSubListWindowView *counterWindow, *flagWindow;
    u32 inputBits;
    gAuctionSub->counterWindowState = 0;
    gAuctionSub->counterLabelFlag = 1;
    counterWindow = UiObj_Create(0, 0x1c4, AuctionSub_HandleCounterListMessage, 0);
    flagWindow = UiObj_Create(0, 0x1c4, AuctionSub_HandleFlagChoiceListMessage, 0);
    AuctionSub_HasAnyProgressChoiceFlag();
    UiTextPanel_SetGroupOffset(0, 0, -0xac);
    UiTextPanel_Show(0, 0x80, 0x3e98, 0);
    UiTextPanel_SetGroupOffset(2, 0, 0xad);
    UiTextPanel_Show(1, 0x81, 0x23de, 0);
    UiObj_SetHitTestEnabled(flagWindow->listState, 0);
    UiObj_SetVisible(flagWindow, 0);
    for (;;) {
        s32 counterWindowState = gAuctionSub->counterWindowState;
        if (counterWindowState > 1) break;
        if (counterWindowState == 1) {
            inputBits = Pad_GetPressed();
            if (UiTextPanel_GetTouchStateById(0x80) == 3) {
                inputBits = 0x400;
                Touch_ClearFlags();
                task->yieldCallback(1);
            }
            if (inputBits & 0x400) {
                Sound_PlayMenuEffect(0xc);
                UiObj_SetVisible(flagWindow, 1);
                UiTextPanel_SetNormalBrightnessById(0x80, 0);
                UiObj_SetHitTestEnabled(counterWindow->listState, 0);
                UiObj_SetHitTestEnabled(flagWindow->listState, 1);
                gAuctionSub->counterLabelFlag = 0;
                Pad_ClearPressed();
                for (;;) {
                    inputBits = Pad_GetPressed();
                    if (gAuctionSub->flagListExitRequested != 0) {
                        inputBits = 2;
                        Touch_ClearFlags();
                        task->yieldCallback(1);
                    }
                    if (inputBits & 2) {
                        Sound_PlayMenuEffect(4);
                        break;
                    }
                    task->yieldCallback(1);
                }
                Pad_ClearPressed();
                gAuctionSub->counterLabelFlag = 1;
                UiObj_SetHitTestEnabled(flagWindow->listState, 0);
                UiObj_SetHitTestEnabled(counterWindow->listState, 1);
                UiObj_SetVisible(flagWindow, 0);
                UiTextPanel_SetNormalBrightnessById(0x80, 1);
            }
        }
        task->yieldCallback(1);
    }
    UiTextPanel_HideById(0x80);
    UiTextPanel_HideById(0x81);
    UiObj_RequestDestroy(counterWindow);
    UiObj_RequestDestroy(flagWindow);
w1:
    if (UiObj_TestRegistryAbsence(counterWindow) == 0) {
        task->yieldCallback(1);
        goto w1;
    }
w2:
    if (UiObj_TestRegistryAbsence(flagWindow) == 0) {
        task->yieldCallback(1);
        goto w2;
    }
}

#pragma opt_lifetimes reset
