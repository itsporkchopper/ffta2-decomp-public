#include "auction_data.h"
#include "auction_sub_state.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct { u8 values[4]; } SlotValueBytes;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(u32); } AuctionSubTaskView;
typedef struct { u8 pad[0x7c]; void *listWidget; } AuctionActionChoiceWindowPrefixView;

extern AuctionSubState *gAuctionSub;
extern SlotValueBytes gAuctionFirstBidderSlotValue0;

extern AuctionActionChoiceWindowPrefixView *UiObj_Create(u32, u32, void *, u32);
extern void UiObj_SetHitTestEnabled(void *, u32);
extern void Obj_ShowMessageAndWaitForClose(void *, u32, u32, u32, u32, u32, u32);
extern s32 Obj_RunMessagePromptAndCompareChoice(void *, u32, u32, u32, u32, u32);
extern void AuctionSub_ApplyDisplayedValueDeduction(void *, u32, u32);
extern void UiObj_RequestDestroy(void *);
extern s32 UiObj_TestRegistryAbsence(void *);
extern s32 AuctionSub_HandleActionChoiceListMessage(void);

s32 AuctionSub_RunActionChoiceList(AuctionSubTaskView *task)
{
    AuctionActionChoiceWindowPrefixView *createdObject;
    u8 initialSlotValue0, initialSlotValue1, initialSlotValue2, initialSlotValue3;
    s32 res;
    u32 one;
    SlotValueBytes slotValues;
    u8 currentSlotValue0, currentSlotValue1, currentSlotValue2, currentSlotValue3;

    gAuctionSub->selectedActionChoice = -1;
    createdObject = UiObj_Create(0, 0x1c4, AuctionSub_HandleActionChoiceListMessage, 0);
    initialSlotValue0 = gAuctionFirstBidderSlotValue0.values[0];
    initialSlotValue1 = gAuctionFirstBidderSlotValue0.values[1];
    initialSlotValue2 = gAuctionFirstBidderSlotValue0.values[2];
    initialSlotValue3 = gAuctionFirstBidderSlotValue0.values[3];
    for (;;) {
        s32 selectedChoice = gAuctionSub->selectedActionChoice;
        if (selectedChoice >= 0 && selectedChoice <= 3) {
            AuctionSubState *g;
            AuctionActionChoiceData *choiceData;
            s32 choiceIndex;
            u32 z;
            UiObj_SetHitTestEnabled(createdObject->listWidget, 0);
            g = gAuctionSub;
            choiceIndex = g->selectedActionChoice;
            choiceData = Auction_GetActionChoiceData(0) + 1 + choiceIndex;
            z = 0;
            if (choiceData->threshold > g->availableBalance) {
                Obj_ShowMessageAndWaitForClose(task, 0xac19, 0x40, z, 0, 0, 0);
            } else {
                currentSlotValue2 = gAuctionFirstBidderSlotValue0.values[2];
                currentSlotValue0 = gAuctionFirstBidderSlotValue0.values[0];
                currentSlotValue1 = gAuctionFirstBidderSlotValue0.values[1];
                slotValues.values[2] = currentSlotValue2;
                currentSlotValue3 = gAuctionFirstBidderSlotValue0.values[3];
                slotValues.values[0] = currentSlotValue0;
                ((volatile SlotValueBytes *)&slotValues)->values[1] = currentSlotValue1;
                ((volatile SlotValueBytes *)&slotValues)->values[3] = currentSlotValue3;
                if (slotValues.values[choiceIndex] >= choiceData->bidderSlot) {
                    Obj_ShowMessageAndWaitForClose(task, 0xac18, 0x40, z, 0, 0, 0);
                } else if (Obj_RunMessagePromptAndCompareChoice(task, 0xac1c + choiceIndex, 0x40, z, 0, 0) == 0) {
                    s32 choiceIndex;
                    AuctionSub_ApplyDisplayedValueDeduction(task, choiceData->threshold, 0x64);
                    choiceIndex = gAuctionSub->selectedActionChoice;
                    slotValues.values[choiceIndex] = slotValues.values[choiceIndex] + 1;
                    gAuctionFirstBidderSlotValue0.values[0] = slotValues.values[0];
                    gAuctionFirstBidderSlotValue0.values[1] = slotValues.values[1];
                    gAuctionFirstBidderSlotValue0.values[2] = slotValues.values[2];
                    gAuctionFirstBidderSlotValue0.values[3] = slotValues.values[3];
                }
            }
            gAuctionSub->selectedActionChoice = -1;
            UiObj_SetHitTestEnabled(createdObject->listWidget, 1);
        }
        selectedChoice = gAuctionSub->selectedActionChoice;
        if (selectedChoice == 4) {
            res = 1;
            break;
        }
        if (selectedChoice == 5) {
            UiObj_SetHitTestEnabled(createdObject->listWidget, 0);
            gAuctionSub->selectedActionChoice = -1;
            if (Obj_RunMessagePromptAndCompareChoice(task, 0xac1a, 0x40, 0, 0, 0) == 0) {
                res = 0;
                Obj_ShowMessageAndWaitForClose(task, 0xac1b, 0x40, 0, 0, 0, 0);
                UiObj_SetHitTestEnabled(createdObject->listWidget, 1);
                gAuctionFirstBidderSlotValue0.values[0] = initialSlotValue0;
                gAuctionFirstBidderSlotValue0.values[1] = initialSlotValue1;
                gAuctionFirstBidderSlotValue0.values[2] = initialSlotValue2;
                gAuctionFirstBidderSlotValue0.values[3] = initialSlotValue3;
                break;
            }
            UiObj_SetHitTestEnabled(createdObject->listWidget, 1);
        }
        task->yieldCallback(1);
    }
    UiObj_RequestDestroy(createdObject);
    if (res != 0) {
        UiObj_RequestDestroy(gAuctionSub->availableBalanceWindow);
    }
    one = 1;
w1:
    if (UiObj_TestRegistryAbsence(createdObject) == 0) {
        task->yieldCallback(one);
        goto w1;
    }
    if (res != 0) {
        void *w;
        one = 1;
        w = gAuctionSub->availableBalanceWindow;
w2:
        if (UiObj_TestRegistryAbsence(w) == 0) {
            task->yieldCallback(one);
            goto w2;
        }
        gAuctionSub->availableBalanceWindow = 0;
    }
    return res;
}
