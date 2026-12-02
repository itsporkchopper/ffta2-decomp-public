#include "pad.h"
#include "ui_object.h"
#include "auction_state.h"
#include "ui_list.h"



typedef struct {
    UiObj base;
    UiList *list;
    u8 hitRects[1];
} AuctionProgressDetailListWindowView;

extern AuctionControl gAuction;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, void *, s32, void *);
extern void UiObj_SetRect(AuctionProgressDetailListWindowView *, s32, s32, s32, s32);
extern UiChildListElement *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiList_InitHitRects(void *, void *, s32, s32);
extern void Auction_UpdateProgressDetailText(AuctionProgressDetailListWindowView *);
extern void Auction_DrawProgressDetailListItem(void);
extern void UiObj_ShowTree(AuctionProgressDetailListWindowView *);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);



extern s32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(AuctionProgressDetailListWindowView *, s32);

s32 Auction_HandleProgressDetailListMessage(AuctionProgressDetailListWindowView *window, s32 *message)
{
    s32 messageKind = message[0];
    if (messageKind > 5) goto hi;
    if (messageKind < 1) goto Ldef;
    switch (messageKind) { case 1: goto L1; }
    switch (messageKind) { case 4: goto L4; }
    switch (messageKind) { case 5: goto L5; }
    goto Ldef;
hi:
    if (messageKind > 13) goto Ldef;
    if (messageKind < 12) goto Ldef;
    switch (messageKind) { case 12: goto L12; }
    switch (messageKind) { case 13: goto L13; }
    goto Ldef;
L1: {
        UiLayoutHeader *layoutRecord;
        UiChildListElement *listElement;
        void *layoutHandle = gAuction.runtime->dslResource;

        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(&window->base.elementStorage + 0, layoutHandle, 8, window);
        }
        UiObj_SetRect(window, layoutRecord->originX, layoutRecord->originY, layoutRecord->width, layoutRecord->height);
        listElement = UiElement_FindById(&window->base.elementStorage + 0, 0x15);
        window->list = listElement->childList;
        UiList_SetItemDrawCallback(window->list, Auction_DrawProgressDetailListItem);
        if (window->list != 0) window->list->confirmSoundId = -1;
        if (window->list != 0) window->list->cancelSoundId = -1;
        UiList_InitHitRects(window->list, window->hitRects, 0xffff, 0);
        if (window->list != 0) window->list->cancelTextPanelId = 0x81;
        Auction_UpdateProgressDetailText(window);
        UiObj_ShowTree(window);
        goto Lend;
    }
L5:
    HitRects_Register(window->hitRects);
    goto Lend;
L4:
    HitRects_Unregister(window->hitRects);
    goto Lend;
L12: {
        UiList *list;
        s32 pressedKeys, repeatKeys, heldKeys;
        *(u8 *)((u8 *)gAuction.runtime + 0xd63) = 0;
        list = window->list;
        pressedKeys = Pad_GetPressed();
        repeatKeys = Pad_GetRepeat();
        heldKeys = Pad_GetHeld();
        UiList_HandleInput(list, pressedKeys, repeatKeys, heldKeys, Touch_GetFlags());
        goto Lend;
    }
L13:
    Auction_UpdateProgressDetailText(window);
    switch (message[1]) {
    case 0x8001:
        break;
    case 0x8002:
        *(u8 *)((u8 *)gAuction.runtime + 0xd63) = 1;
        break;
    }
    goto Lend;
Ldef:
    return Stub_ReturnZero(window, 0);
Lend:
    return 0;
}
