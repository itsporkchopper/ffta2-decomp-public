#include "types.h"

typedef struct {
    u32 a, b, c, d;
} AuctionExitChoiceMessageRecord;

typedef struct {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    u16 xPlacementOperand;
    u16 yPlacementOperand;
    u32 g;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} AuctionExitChoiceWindowConfig;

#include "save_data.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionExitChoiceTaskAccess;

extern void Msg_CopyRecord(u16 messageId, AuctionExitChoiceMessageRecord *recordOut);
extern SaveAuctionState *Auction_GetSavedState(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(AuctionExitChoiceWindowConfig *windowParameters, AuctionExitChoiceMessageRecord *textInput);
extern s32 Obj_GetWindowChoiceIndexById(u32 objectId);
extern void Obj_SetChoiceDisabledWithTextColorById(u32 objectId, s32 choiceIndex, s32 disabled);
extern void Obj_SetScreenOverlayAlphaById(u32 objectId, s32 v);
extern void Graphics_FadeToBlack(s32, s32);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern void Obj_RequestOpenById(u32 objectId);
extern s32 Obj_GetStateById(u32 windowId);
extern s32 Obj_GetChoiceIndexById(u32 windowId);
extern void Graphics_RequestScreenFadeFromFlags(s32, s32, s32);
extern void Obj_CloseAndDestroy(void *self, u32 *h, s32 flag);

static inline void set_en(void)
{
    *(volatile u16 *)0x4000304 |= 0x8000;
}

s32 Auction_ShowRoundExitChoiceMessage(AuctionExitChoiceTaskAccess *task, s32 messageId, s32 unused)
{
    s32 referenceChoiceMatched = 0;
    s32 k;
    SaveAuctionState *choiceFlags;
    AuctionExitChoiceMessageRecord messageRecord;
    AuctionExitChoiceWindowConfig windowConfig;
    u32 windowId;

    choiceFlags = Auction_GetSavedState();
    Msg_CopyRecord((u16)messageId, &messageRecord);
    MI_CpuFill8(&windowConfig, 0, 0x24);
    windowConfig.transitionMode = 0;
    windowConfig.f3 = 1;
    windowConfig.f0 = 0;
    windowConfig.f1 = 0;
    windowConfig.f6 = 1;
    windowConfig.frameStyle = 0;
    windowConfig.verticalAnchorMode = 0;
    windowConfig.titleSelector = 0;
    windowConfig.revealDelayMode = 1;
    windowConfig.sizeMode = 1;
    windowConfig.xPlacementOperand = 0x7fff;
    windowConfig.yPlacementOperand = 0x7fff;
    windowId = Obj_CreateMessageWindow(&windowConfig, &messageRecord);
    if (!(((u32)choiceFlags->flagBytes[5] << 27) >> 31)) {
        Obj_SetChoiceDisabledWithTextColorById(windowId, Obj_GetWindowChoiceIndexById(windowId), 1);
    }
    Obj_SetScreenOverlayAlphaById(windowId, 0x1f);
    Graphics_FadeToBlack(2, 0);
    Obj_RequestOpenById(windowId);
    k = 1;
w1:
    if (Obj_GetStateById(windowId) != 2) {
        task->yieldCallback(k);
        goto w1;
    }
    *(volatile u16 *)0x4000304 &= ~0x8000;
    k = 1;
w2:
    if (Obj_GetStateById(windowId) == 7) {
        k = Obj_GetChoiceIndexById(windowId);
        if (k == Obj_GetWindowChoiceIndexById(windowId)) referenceChoiceMatched = 1;
    } else if (Obj_GetStateById(windowId) != 9) {
        task->yieldCallback(k);
        goto w2;
    }
    k = 0;
    if (referenceChoiceMatched != 0) {
        Graphics_RequestScreenFadeFromFlags(1, 0, 0);
        task->yieldCallback(1);
    } else {
        set_en();
        Graphics_RequestBlackModeFadeIn(2, 0);
        Obj_SetScreenOverlayAlphaById(windowId, 0);
    }
    Obj_CloseAndDestroy(task, &windowId, 0);
    return referenceChoiceMatched;
}
