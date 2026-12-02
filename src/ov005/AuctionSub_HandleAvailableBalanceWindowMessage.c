#include "auction_sub_window_presets.h"
#include "auction_sub_state.h"
#include "ui_object.h"



extern AuctionSubState *gAuctionSub;

extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void *UiElement_FindById(void *, u32);
extern void UiNumber_SetValue(void *, u32, u32);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern s32 Stub_ReturnZero(void *, u32);

s32 AuctionSub_HandleAvailableBalanceWindowMessage(UiObj *window, s32 *msg)
{
    UiTransitionPreset transitions;
    UiLayoutHeader *layoutRect;

    switch (msg[0]) {
    case 1: {
        u32 layoutResource = gAuctionSub->layoutResource;
        if (window != 0) {
            layoutRect = UiElements_BuildFromLayout(&window->elementStorage, layoutResource, 2, window);
        } else {
            layoutRect = 0;
        }
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitions = gAuctionSubAvailableBalanceWindowTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        break;
    }
    case 8:
        UiNumber_SetValue(UiElement_FindById(&window->elementStorage, 2), 0, gAuctionSub->availableBalance);
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
