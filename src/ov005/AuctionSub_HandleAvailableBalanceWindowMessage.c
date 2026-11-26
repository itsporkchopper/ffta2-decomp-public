#include "types.h"

typedef struct { u16 descriptorStorage[8]; } AuctionSubTransitionStorage;
typedef struct { u8 pad[0x24]; u8 elementGroup[0x20]; } AuctionSubNumericWindowView;
typedef struct { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } AuctionSubLayoutRectView;

extern u8 *gAuctionSub;
extern AuctionSubTransitionStorage gAuctionSubAvailableBalanceWindowTransitions;

extern AuctionSubLayoutRectView *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void *UiElement_FindById(void *, u32);
extern void UiNumber_SetValue(void *, u32, u32);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern s32 Stub_ReturnZero(void *, u32);

s32 AuctionSub_HandleAvailableBalanceWindowMessage(AuctionSubNumericWindowView *window, s32 *msg)
{
    AuctionSubTransitionStorage transitions;
    AuctionSubLayoutRectView *layoutRect;

    switch (msg[0]) {
    case 1: {
        u32 layoutResource = *(u32 *)(gAuctionSub + 0x38);
        if (window != 0) {
            layoutRect = UiElements_BuildFromLayout(window->elementGroup, layoutResource, 2, window);
        } else {
            layoutRect = 0;
        }
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        transitions = gAuctionSubAvailableBalanceWindowTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        break;
    }
    case 8:
        UiNumber_SetValue(UiElement_FindById(window->elementGroup, 2), 0, *(u32 *)(gAuctionSub + 0x158));
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
