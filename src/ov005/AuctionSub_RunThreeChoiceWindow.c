#include "auction_sub_window_presets.h"
#include "auction_sub_state.h"

typedef struct AuctionSubTaskView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
#include "save_data.h"
extern AuctionSubState *gAuctionSub;
extern u32 gAuctionChargeAmountArgument;
extern SaveAuctionState *Auction_GetSavedState(void);
extern void Obj_SetCurrentById(void *);
extern s32 Obj_GetStateById(void *);
extern s32 SaveData_GetFlag(s32);
extern void Sound_PlayMenuEffect(s32);
extern s32 Obj_GetChoiceIndexById(void *);
extern void AuctionSub_SetWindowText(u32, s32);
extern void Obj_ClearCurrentById(void *);
extern void Obj_RequestCloseAndDestroyByIdPointer(void *);
extern void AuctionSub_WaitKeyOrTouch(AuctionSubTaskView *);
extern void AuctionSub_ClearBidderResultFlags(void);
extern void AuctionSub_WaitMessageState(AuctionSubTaskView *, s32);
extern void Obj_SetMessageAutoCloseSuppressedById(void *, s32);
extern s32 Obj_GetWindowChoiceIndexById(void *);
extern void AuctionSub_ApplyDisplayedValueDeduction(AuctionSubTaskView *, u32, s32);
extern void *AuctionSub_CreateThreeChoiceWindow(s32);
extern void UiObj_RequestDestroy(void *);
extern s32 UiObj_TestRegistryAbsence(void *);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);

s32 AuctionSub_RunThreeChoiceWindow(AuctionSubTaskView *task, s32 selectedChoice, void *choiceWindow, ...)
{
    SaveAuctionState *savedState = Auction_GetSavedState();
    s32 windowState, previousChoice, reopenChoiceWindow;
    void *infoWindow;
again:
    Obj_SetCurrentById(choiceWindow);
    previousChoice = selectedChoice - 1;
    for (;;) {
        windowState = Obj_GetStateById(choiceWindow);
        if (windowState == 7) break;
        if (windowState == 9) {
            if (SaveData_GetFlag(0x4a) == 0) {
                Sound_PlayMenuEffect(10);
                task->yieldCallback(1);
                continue;
            }
            Sound_PlayMenuEffect(4);
            selectedChoice = 4;
            break;
        }
        selectedChoice = Obj_GetChoiceIndexById(choiceWindow);
        if (selectedChoice != previousChoice) {
            previousChoice = selectedChoice;
            AuctionSub_SetWindowText(gAuctionSubChoiceHelpMessageIds[selectedChoice], 1);
        }
        task->yieldCallback(1);
    }
    Obj_ClearCurrentById(choiceWindow);
    Obj_RequestCloseAndDestroyByIdPointer(&choiceWindow);
    if (SaveData_GetFlag(0x4a) == 0) {
        AuctionSub_SetWindowText(0xac51, 1);
    } else {
        AuctionSub_SetWindowText(gAuctionSubChoiceResultMessageIds.choiceResultMessageIds[selectedChoice], 1);
    }
w1:
    if (Obj_GetStateById(choiceWindow) != 6) {
        task->yieldCallback(1);
        goto w1;
    }
    AuctionSub_WaitKeyOrTouch(task);
    if (SaveData_GetFlag(0x4a) == 0) {
        AuctionSub_ClearBidderResultFlags();
        AuctionSub_SetWindowText(0xac02, 1);
        AuctionSub_WaitKeyOrTouch(task);
        AuctionSub_WaitMessageState(task, 6);
    } else if (selectedChoice == 0) {
        Obj_SetMessageAutoCloseSuppressedById(gAuctionSub->messageWindowId, 1);
        AuctionSub_SetWindowText(0xac01, 1);
        for (;;) {
            windowState = Obj_GetStateById(gAuctionSub->messageWindowId);
            if (windowState == 7) {
                s32 confirmedChoiceIndex = Obj_GetChoiceIndexById(gAuctionSub->messageWindowId);
                if (confirmedChoiceIndex == Obj_GetWindowChoiceIndexById(gAuctionSub->messageWindowId)) reopenChoiceWindow = 0;
                else reopenChoiceWindow = 1;
                break;
            }
            if (windowState == 9) {
                reopenChoiceWindow = 1;
                break;
            }
            task->yieldCallback(1);
        }
        Obj_SetMessageAutoCloseSuppressedById(gAuctionSub->messageWindowId, 0);
        if (reopenChoiceWindow == 0) {
            if (gAuctionSub->availableBalance < gAuctionChargeAmountArgument) {
                AuctionSub_SetWindowText(0xac03, 1);
                reopenChoiceWindow = 1;
            } else {
                AuctionSub_ClearBidderResultFlags();
                AuctionSub_SetWindowText(0xac02, 1);
                AuctionSub_ApplyDisplayedValueDeduction(task, gAuctionChargeAmountArgument, 10);
            }
        } else {
            AuctionSub_SetWindowText(0xac04, 1);
        }
        AuctionSub_WaitKeyOrTouch(task);
        if (reopenChoiceWindow == 1) {
            choiceWindow = AuctionSub_CreateThreeChoiceWindow(selectedChoice);
            goto again;
        }
        AuctionSub_WaitMessageState(task, 6);
    } else {
        AuctionSub_WaitMessageState(task, 6);
    }
    gAuctionSub->messageWindowId = (void *)-1;
    if (selectedChoice != 0 || (((u32)savedState->flagBytes[3] << 28) >> 31) == 0) {
        if (gAuctionSub->availableBalanceWindow != 0) UiObj_RequestDestroy(gAuctionSub->availableBalanceWindow);
    }
    if (gAuctionSub->chargeAmountWindow != 0) UiObj_RequestDestroy(gAuctionSub->chargeAmountWindow);
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        if (gAuctionSub->itemPreviewWindow != 0) UiObj_RequestDestroy(gAuctionSub->itemPreviewWindow);
    }
    if (selectedChoice != 0 || (((u32)savedState->flagBytes[3] << 28) >> 31) == 0) {
        infoWindow = gAuctionSub->availableBalanceWindow;
        if (infoWindow != 0) {
            wl1:
            if (UiObj_TestRegistryAbsence(infoWindow) == 0) {
                task->yieldCallback(1);
                goto wl1;
            }
            gAuctionSub->availableBalanceWindow = 0;
        }
    }
    infoWindow = gAuctionSub->chargeAmountWindow;
    if (infoWindow != 0) {
        wl2:
        if (UiObj_TestRegistryAbsence(infoWindow) == 0) {
            task->yieldCallback(1);
            goto wl2;
        }
        gAuctionSub->chargeAmountWindow = 0;
    }
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        infoWindow = gAuctionSub->itemPreviewWindow;
        if (infoWindow != 0) {
            wl3:
            if (UiObj_TestRegistryAbsence(infoWindow) == 0) {
                task->yieldCallback(1);
                goto wl3;
            }
            gAuctionSub->itemPreviewWindow = 0;
        }
    }
    return selectedChoice;
}
