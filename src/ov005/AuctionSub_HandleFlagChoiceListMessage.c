#include "auction_sub_state.h"
#include "ui_object.h"
#include "pad.h"
#include "ui_list.h"

typedef struct AuctionFlagChoiceListMessageView { s32 messageId; s32 controlCode; } AuctionFlagChoiceListMessageView;
typedef struct AuctionFlagChoiceWindowView { u8 pad[0x7c]; UiList *listState; u8 hitRectStorage[1]; } AuctionFlagChoiceWindowView;
extern AuctionSubState *gAuctionSub;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, s32, s32, void *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern UiElement *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiList_InitHitRects(void *, void *, s32, s32);
extern void UiObj_ShowTree(void *);
extern void AuctionSub_UpdateFlagChoiceHelpText(void *);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);



extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *, u32, u32, u32, u32);
extern s32 Stub_ReturnZero(void *, s32);
extern s32 AuctionSub_DrawFlagChoiceRow(void);

s32 AuctionSub_HandleFlagChoiceListMessage(AuctionFlagChoiceWindowView *object, AuctionFlagChoiceListMessageView *message)
{
    s32 messageId = message->messageId;
    if (messageId > 5) goto hi;
    if (messageId < 1) goto Ldef;
    switch (messageId) { case 1: goto L1; }
    switch (messageId) { case 4: goto L4; }
    switch (messageId) { case 5: goto L5; }
    goto Ldef;
hi:
    if (messageId > 13) goto Ldef;
    if (messageId < 12) goto Ldef;
    switch (messageId) { case 12: goto L12; }
    switch (messageId) { case 13: goto L13; }
    goto Ldef;
L1:
    {
        UiLayoutHeader *layoutHeader;
        s32 layoutResource;
        AuctionSubState *auctionSub = gAuctionSub;
        layoutResource = auctionSub->layoutResource;
        if (object == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, layoutResource, 8, object);
        }
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        object->listState = ((UiChildListElement *)UiElement_FindById(&((UiObj *)object)->elementStorage, 0x15))->childList;
        UiList_SetItemDrawCallback(object->listState, AuctionSub_DrawFlagChoiceRow);
        if (object->listState != 0) object->listState->confirmSoundId = -1;
        if (object->listState != 0) object->listState->cancelSoundId = -1;
        UiList_InitHitRects(object->listState, (u8 *)object + 0x80, 0xffff, 0);
        if (object->listState != 0) object->listState->cancelTextPanelId = 0x81;
        AuctionSub_UpdateFlagChoiceHelpText(object);
        UiObj_ShowTree(object);
        goto Lend;
    }
L5:
    HitRects_Register((u8 *)object + 0x80);
    goto Lend;
L4:
    HitRects_Unregister((u8 *)object + 0x80);
    goto Lend;
L12:
    {
        UiList *listState;
        u32 pressedKeys, repeatKeys, heldKeys;
        gAuctionSub->flagListExitRequested = 0;
        listState = object->listState;
        pressedKeys = Pad_GetPressed();
        repeatKeys = Pad_GetRepeat();
        heldKeys = Pad_GetHeld();
        UiList_HandleInput(listState, pressedKeys, repeatKeys, heldKeys, Touch_GetFlags());
        goto Lend;
    }
L13:
    AuctionSub_UpdateFlagChoiceHelpText(object);
    if (message->controlCode != 0x8001) {
        if (message->controlCode == 0x8002) gAuctionSub->flagListExitRequested = 1;
    }
    goto Lend;
Ldef:
    return Stub_ReturnZero(object, 0);
Lend:
    return 0;
}
