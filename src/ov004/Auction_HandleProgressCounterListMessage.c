#include "types.h"

typedef struct {
    u8 pad[0xc4];
    u32 p0 : 4;
    s32 b4 : 1;
    s32 b5 : 1;
    u32 b6 : 1;
} AuctionProgressListInputAccess;

typedef struct {
    u8 pad[0x7c];
    AuctionProgressListInputAccess *list;
} AuctionProgressListWindowAccess;

typedef struct {
    u16 progressCounters[10];
    u8 pad[0x8c];
    u8 x0 : 1;
    u8 x1 : 1;
    u8 x2 : 1;
    u8 x3 : 1;
    u8 x4 : 1;
    u8 x5 : 1;
    u8 x6 : 1;
    u8 x7 : 1;
    u8 y0 : 1;
    u8 y1 : 1;
    u8 y2 : 1;
} AuctionProgressCounterAccess;

typedef struct Gs_ {
    u8 pad[0xd60];
    s8 d60;
    u8 pad2[0xd];
    s8 a6e[10];
    s8 a78[10];
} Gs;

typedef struct {
    u8 pad[8];
    u8 *g;
} Glob;

extern struct { u8 pad[8]; u8 *g; } gAuction;
extern s32 Stub_ReturnZero(AuctionProgressListWindowAccess *, s32);
extern void UiObj_SetRect(AuctionProgressListWindowAccess *, s32, s32, s32, s32);
extern void *UiElements_BuildFromLayout(void *, void *, s32, void *);
extern void *UiElement_FindById(void *, s32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiObj_ShowTree(AuctionProgressListWindowAccess *);
extern void Auction_DrawProgressCounterListItem(void);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void UiList_HandleInput(void *, s32, s32, s32, s32);
extern AuctionProgressCounterAccess *Auction_GetSavedState(void);
extern void Auction_PlaySound(s32);

#define GS8(off) (*(s8 *)(gAuction.g + (off)))

typedef struct {
    u8 pad[8];
    u8 *ctx2;
} X;

s32 Auction_HandleProgressCounterListMessage(AuctionProgressListWindowAccess *window, s32 *message)
{
    switch (message[0]) {
    case 1: {
        void *layoutRecord;
        void *listElement;
        void *layoutHandle = *(void **)(gAuction.g + 0x2c);
        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutHandle, 6, window);
        }
        {
            s16 *layoutRect = layoutRecord;
            UiObj_SetRect(window, layoutRect[2], layoutRect[3], (u16)layoutRect[4], (u16)layoutRect[5]);
        }
        listElement = UiElement_FindById((u8 *)window + 0x24, 0x15);
        window->list = *(AuctionProgressListInputAccess **)((u8 *)listElement + 0x14);
        if (window->list != 0) window->list->b6 = 1;
        UiList_SetItemDrawCallback(window->list, Auction_DrawProgressCounterListItem);
        UiObj_ShowTree(window);
        break;
    }
    case 12: {
        s32 pressedKeys = Pad_GetPressed();
        s32 touchFlags = Touch_GetFlags();
        s32 repeatKeys, heldKeys;
        if (window->list->b4 && window->list->b5 && (touchFlags & 2)) {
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
            if (GS8(0xd60) != 0) GS8(0xd61) = 1;
            break;
        case 0x8002:
            if (GS8(0xd60) != 0) GS8(0xd61) = 1;
            break;
        }
        break;
    case 4:
    case 5:
        break;
    case 8: {
        u8 *counterLimitRows = *(u8 **)(gAuction.g + 0x95c);
        AuctionProgressCounterAccess *counterRecord;
        u16 *targetCounters;
        s32 counterUpdatePerformed, newAnimationStarted;
        *(volatile s8 *)(gAuction.g + 0xd62) = GS8(0xd62) + 1;
        if ((GS8(0xd62) & 0xf) == 0) {
            counterRecord = Auction_GetSavedState();
            counterUpdatePerformed = 0;
            newAnimationStarted = counterUpdatePerformed;
            targetCounters = (u16 *)(gAuction.g + 0x9f4);
    if (!newAnimationStarted && counterRecord->progressCounters[0] < targetCounters[0]) {
        counterRecord->progressCounters[0] = counterRecord->progressCounters[0] + 1;
        if (counterRecord->progressCounters[0] > 999) counterRecord->progressCounters[0] = 999;
        if (!(counterLimitRows[0] > counterRecord->progressCounters[0]) && !counterRecord->x1) {
            GS8(0xd64 + 0) = 1;
        }
        if (GS8(0xd6e + 0) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 0) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[1] < targetCounters[1]) {
        counterRecord->progressCounters[1] = counterRecord->progressCounters[1] + 1;
        if (counterRecord->progressCounters[1] > 999) counterRecord->progressCounters[1] = 999;
        if (!(counterLimitRows[4] > counterRecord->progressCounters[1]) && !counterRecord->x2) {
            GS8(0xd64 + 1) = 1;
        }
        if (GS8(0xd6e + 1) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 1) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[2] < targetCounters[2]) {
        counterRecord->progressCounters[2] = counterRecord->progressCounters[2] + 1;
        if (counterRecord->progressCounters[2] > 999) counterRecord->progressCounters[2] = 999;
        if (!(counterLimitRows[8] > counterRecord->progressCounters[2]) && !counterRecord->x3) {
            GS8(0xd64 + 2) = 1;
        }
        if (GS8(0xd6e + 2) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 2) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[3] < targetCounters[3]) {
        counterRecord->progressCounters[3] = counterRecord->progressCounters[3] + 1;
        if (counterRecord->progressCounters[3] > 999) counterRecord->progressCounters[3] = 999;
        if (!(counterLimitRows[12] > counterRecord->progressCounters[3]) && !counterRecord->x4) {
            GS8(0xd64 + 3) = 1;
        }
        if (GS8(0xd6e + 3) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 3) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[4] < targetCounters[4]) {
        counterRecord->progressCounters[4] = counterRecord->progressCounters[4] + 1;
        if (counterRecord->progressCounters[4] > 999) counterRecord->progressCounters[4] = 999;
        if (!(counterLimitRows[16] > counterRecord->progressCounters[4]) && !counterRecord->x5) {
            GS8(0xd64 + 4) = 1;
        }
        if (GS8(0xd6e + 4) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 4) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[5] < targetCounters[5]) {
        counterRecord->progressCounters[5] = counterRecord->progressCounters[5] + 1;
        if (counterRecord->progressCounters[5] > 999) counterRecord->progressCounters[5] = 999;
        if (!(counterLimitRows[20] > counterRecord->progressCounters[5]) && !counterRecord->x6) {
            GS8(0xd64 + 5) = 1;
        }
        if (GS8(0xd6e + 5) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 5) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[6] < targetCounters[6]) {
        counterRecord->progressCounters[6] = counterRecord->progressCounters[6] + 1;
        if (counterRecord->progressCounters[6] > 999) counterRecord->progressCounters[6] = 999;
        if (!(counterLimitRows[24] > counterRecord->progressCounters[6]) && !counterRecord->x7) {
            GS8(0xd64 + 6) = 1;
        }
        if (GS8(0xd6e + 6) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 6) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[7] < targetCounters[7]) {
        counterRecord->progressCounters[7] = counterRecord->progressCounters[7] + 1;
        if (counterRecord->progressCounters[7] > 999) counterRecord->progressCounters[7] = 999;
        if (!(counterLimitRows[28] > counterRecord->progressCounters[7]) && !counterRecord->y0) {
            GS8(0xd64 + 7) = 1;
        }
        if (GS8(0xd6e + 7) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 7) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[8] < targetCounters[8]) {
        counterRecord->progressCounters[8] = counterRecord->progressCounters[8] + 1;
        if (counterRecord->progressCounters[8] > 999) counterRecord->progressCounters[8] = 999;
        if (!(counterLimitRows[32] > counterRecord->progressCounters[8]) && !counterRecord->y1) {
            GS8(0xd64 + 8) = 1;
        }
        if (GS8(0xd6e + 8) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 8) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
    if (!newAnimationStarted && counterRecord->progressCounters[9] < targetCounters[9]) {
        counterRecord->progressCounters[9] = counterRecord->progressCounters[9] + 1;
        if (counterRecord->progressCounters[9] > 999) counterRecord->progressCounters[9] = 999;
        if (!(counterLimitRows[36] > counterRecord->progressCounters[9]) && !counterRecord->y2) {
            GS8(0xd64 + 9) = 1;
        }
        if (GS8(0xd6e + 9) == 0) {
            newAnimationStarted = 1;
            GS8(0xd6e + 9) = newAnimationStarted;
        }
        counterUpdatePerformed = 1;
    }
            if (counterUpdatePerformed) {
                Auction_PlaySound(0x8007);
            } else {
                GS8(0xd60) = 1;
            }
        }
        {
        s32 zeroValue, counterIndex;
        counterIndex = 0;
        zeroValue = counterIndex;
        goto cond;
body:
        {
            u8 *runtimeBase = gAuction.g;
            s8 *animationStages = (s8 *)((s32)runtimeBase + 0xd6e);
            s8 animationStage = animationStages[counterIndex];
            if (animationStage != 0 && animationStage < 8) {
                s8 *animationTicks;
                *(s8 *)(runtimeBase + 0xd60) = zeroValue;
                animationTicks = (s8 *)(gAuction.g + 0xd78);
                animationTicks[counterIndex] = animationTicks[counterIndex] + 1;
                if (*(s8 *)(gAuction.g + counterIndex + 0xd78) == 6) {
                    animationStages = (s8 *)(gAuction.g + 0xd6e);
                    animationStages[counterIndex] = animationStages[counterIndex] + 1;
                    *(s8 *)(gAuction.g + counterIndex + 0xd78) = zeroValue;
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
