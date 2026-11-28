#include "types.h"

typedef struct AuctionCounterListMessagePrefixView { s32 messageId; s32 controlCode; } AuctionCounterListMessagePrefixView;
typedef struct AuctionCounterListStatePrefixView { u8 pad[0xb9]; u8 confirmSoundId; u8 pad2; s8 navigationSoundId; u8 pad3[8]; s32 b4 : 4; s32 hitTestEnabled : 1; s32 b6 : 1; s32 b7 : 26; } AuctionCounterListStatePrefixView;
typedef struct AuctionCounterListLayoutHeaderView { u8 p0[4]; s16 xOrigin; s16 yOrigin; u16 width; u16 height; } AuctionCounterListLayoutHeaderView;
typedef struct AuctionCounterListWindowPrefixView { u8 pad[0x7c]; AuctionCounterListStatePrefixView *listState; } AuctionCounterListWindowPrefixView;
typedef struct AuctionCounterListContextPrefixView { u8 pad0[0x38]; s32 layoutResource; u8 pad1[0x3ee - 0x3c]; u8 counterWindowState; } AuctionCounterListContextPrefixView;
typedef struct Pair { u16 a,b; } Pair;
typedef struct AuctionCounterTransitionStorageView { Pair transitionDescriptorStorage[4]; } AuctionCounterTransitionStorageView;
extern AuctionCounterListContextPrefixView *gAuctionSub;
extern AuctionCounterTransitionStorageView gAuctionSubCounterListTransitionPreset;
extern AuctionCounterListLayoutHeaderView *UiElements_BuildFromLayout(void *, s32, s32, void *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern u8 *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern void UiList_HandleInput(void *, u32, u32, u32, u32);
extern s32 Stub_ReturnZero(void *, s32);
extern s32 AuctionSub_DrawCounterRow(void *, void *, void *, u32);

s32 AuctionSub_HandleCounterListMessage(AuctionCounterListWindowPrefixView *counterWindow, AuctionCounterListMessagePrefixView *message)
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
        AuctionCounterListLayoutHeaderView *layoutHeader;
        AuctionCounterTransitionStorageView transitions;
        s32 layoutResource;
        AuctionCounterListContextPrefixView *auctionContext = gAuctionSub;
        layoutResource = auctionContext->layoutResource;
        if (counterWindow == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout((u8 *)counterWindow + 0x24, layoutResource, 6, counterWindow);
        }
        UiObj_SetRect(counterWindow, layoutHeader->xOrigin, layoutHeader->yOrigin, layoutHeader->width, layoutHeader->height);
        counterWindow->listState = *(AuctionCounterListStatePrefixView **)(UiElement_FindById((u8 *)counterWindow + 0x24, 0x15) + 0x14);
        UiList_SetItemDrawCallback(counterWindow->listState, AuctionSub_DrawCounterRow);
        if (counterWindow->listState != 0) counterWindow->listState->navigationSoundId = -1;
        if (counterWindow->listState != 0) counterWindow->listState->confirmSoundId = 4;
        {
            u32 transitionPairCount=4;
            Pair *transitionPairDestination = transitions.transitionDescriptorStorage;
            const Pair *transitionPairSource = gAuctionSubCounterListTransitionPreset.transitionDescriptorStorage;
            do { *transitionPairDestination = *transitionPairSource; transitionPairSource++; transitionPairDestination++; } while (--transitionPairCount != 0);
        }
        UiObj_ConfigureTransitions(counterWindow, &transitions);
        UiObj_ShowTree(counterWindow);
        goto Lend;
    }
L4:
        goto Lend;
L5:
        gAuctionSub->counterWindowState = 1;
        goto Lend;
L12:
    {
        u32 effectivePressedKeys = Pad_GetPressed();
        u32 touchInputBits = Touch_GetFlags();
        u32 repeatKeys;
        if (counterWindow->listState->hitTestEnabled && counterWindow->listState->b6 && (touchInputBits & 2)) {
            if (UiTextPanel_GetTouchStateById(0x81) == 3) effectivePressedKeys = 2;
        }
        repeatKeys = Pad_GetRepeat();
        UiList_HandleInput(counterWindow->listState, effectivePressedKeys, repeatKeys, Pad_GetHeld(), touchInputBits);
        goto Lend;
    }
L13:
        switch (message->controlCode) {
        case 0x8000: break;
        case 0x8001: gAuctionSub->counterWindowState = 2; break;
        case 0x8002: gAuctionSub->counterWindowState = 2; break;
        }
        goto Lend;
Ldef:
        return Stub_ReturnZero(counterWindow, 0);
Lend:
    return 0;
}
