#include "types.h"

typedef struct {
    u32 a, b, c, d;
} AuctionExitChoiceMessageRecord;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u16 e;
    u16 f;
    u32 g;
    u32 h;
    u32 i;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} AuctionExitChoiceWindowConfig;

typedef struct { u8 pad0[0xa1]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; } AuctionExitChoiceFlagAccess;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionExitChoiceTaskAccess;

extern void Msg_CopyRecord(u16 a, AuctionExitChoiceMessageRecord *u);
extern u8 *Auction_GetSavedState(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(AuctionExitChoiceWindowConfig *t, AuctionExitChoiceMessageRecord *u);
extern s32 Obj_GetWindowChoiceIndexById(u32 h);
extern void Obj_SetChoiceDisabledWithTextColorById(u32 h, s32 a, s32 b);
extern void Obj_SetScreenOverlayAlphaById(u32 h, s32 v);
extern void Graphics_FadeToBlack(s32, s32);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern void Obj_RequestOpenById(u32 h);
extern s32 Obj_GetStateById(u32 h);
extern s32 Obj_GetChoiceIndexById(u32 h);
extern void Graphics_RequestScreenFadeFromFlags(s32, s32, s32);
extern void Obj_CloseAndDestroy(void *self, u32 *h, s32 v);

static inline void set_en(void)
{
    *(volatile u16 *)0x4000304 |= 0x8000;
}

s32 Auction_ShowRoundExitChoiceMessage(AuctionExitChoiceTaskAccess *task, s32 messageId, s32 unused)
{
    s32 referenceChoiceMatched = 0;
    s32 k;
    AuctionExitChoiceFlagAccess *choiceFlags;
    AuctionExitChoiceMessageRecord messageRecord;
    AuctionExitChoiceWindowConfig windowConfig;
    u32 windowId;

    choiceFlags = (AuctionExitChoiceFlagAccess *)Auction_GetSavedState();
    Msg_CopyRecord((u16)messageId, &messageRecord);
    MI_CpuFill8(&windowConfig, 0, 0x24);
    windowConfig.c = 0;
    windowConfig.f3 = 1;
    windowConfig.f0 = 0;
    windowConfig.f1 = 0;
    windowConfig.f6 = 1;
    windowConfig.d = 0;
    windowConfig.b = 0;
    windowConfig.h = 0;
    windowConfig.i = 1;
    windowConfig.a = 1;
    windowConfig.e = 0x7fff;
    windowConfig.f = 0x7fff;
    windowId = Obj_CreateMessageWindow(&windowConfig, &messageRecord);
    if (!choiceFlags->b4) {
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
